#include "../Serie.h"
#include <optional>

using namespace models;

Serie::Serie(std::string name, int year, std::string category, std::string posterName)
    : name(name), year(year), category(category), posterName(posterName), seasonNumber(0), lastWatched(""), episodeNumber(0), timeStamp("")
{}

void Serie::del() const
{
    for(auto const& s:seasons)
    {
        s.del(name, year);
    }
    if(posterName!="")
        utilities::FileUtility::deleteFile(posterName);
    std::string querry = "DELETE FROM series WHERE name = $1 AND year = $2;";

    db->execSqlSync(querry, name, year);
}

void Serie::insert() const
{
    
    // Call the function with bound parameters; avoid PERFORM inside a string
    std::string querry = "SELECT public.insertserie(NULLIF($1,''), NULLIF($2,0), NULLIF($3,''), NULLIF($4,''))";
    std::optional<std::string> catOpt = category.empty() ? std::nullopt : std::optional<std::string>(category);
    std::optional<std::string> posterOpt = posterName.empty() ? std::nullopt : std::optional<std::string>(posterName.substr(0, posterName.find_last_of('.')));

    if(posterName!="")
        db->execSqlSync("INSERT INTO files(filename,fileextension) VALUES(NULLIF($1,''),NULLIF($2,''))", posterName.substr(0, posterName.find_last_of('.')), posterName.substr(posterName.find_last_of('.') + 1, posterName.size()));

    db->execSqlSync(querry, name, year, catOpt, posterOpt);

    for(auto const& s :seasons)
    {
        s.insert(name,year);
    }
}

Json::Value Serie::toJson() const
{
    Json::Value j;
    j["name"] = name;
    j["year"] = year;
    j["category"] = category.empty() ? Json::Value(Json::nullValue) : Json::Value(category);
    j["posterName"] = posterName.empty() ? Json::Value(Json::nullValue) : Json::Value(posterName);
    j["seasons"] = Querry<Season>::toJsonArr(seasons);
    j["noOfSeasons"] = seasons.size();

    if(episodeNumber!=0)
    {
        j["episodeNumber"] = episodeNumber;
        j["seasonNumber"] = seasonNumber;
        j["timeStamp"] = timeStamp;
        j["lastWatched"] = lastWatched;
    }

    return j;
}

Serie Serie::fromJson(const Json::Value& j)
{
    std::string name = j.get("name", "").asString();
    std::string posterName = j.get("posterName", "").asString();
    std::string category = j.get("category", "").asString();
    int year = j.get("year", 0).asInt();

    std::vector<Season> seasons;

    for (auto const& s : j.get("seasons","[]"))
    {
        seasons.push_back(Season::fromJson(s));
    }

    Serie s(name, year, category, posterName);
    s.setSeasons(seasons);
    return s;
}

void Serie::setSeasons(const std::vector<Season>& seasons)
{
    this->seasons = seasons;
}


std::vector<Season> &Serie::getSeasons()
{
    return seasons;
}

std::string Serie::getName() const
{
    return name;
}
int Serie::getYear() const
{
    return year;
}

void Serie::setLastWatched(const int &episodeNumber,
                            const int &seasonNumber,
                            const std::string &timeStamp,
                            const std::string &lastWatched)
{
    this->episodeNumber = episodeNumber;
    this->seasonNumber = seasonNumber;
    this->timeStamp = timeStamp;
    this->lastWatched = lastWatched;
}