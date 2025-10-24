#include "../Season.h"
#include <optional>

using namespace models;

Season::Season(int seasonNumber, std::string name)
    :seasonNumber(seasonNumber),name(name)
{}

void Season::del(std::string serieName, int year) const
{
    for(auto const& e:episodes)
    {
        e.del();
    }
    std::string querry = "DELETE FROM seasons WHERE serieid = (SELECT id FROM series WHERE name = $1 AND year = $2) AND seasonnumber = $3;";
    db->execSqlSync(querry, serieName, year, seasonNumber);
}

void Season::insert(std::string serieName, int year) const
{
    std::string querry = "SELECT public.insertseason(NULLIF($1,''), NULLIF($2,0), NULLIF($3,0), NULLIF($4,''))";
    std::optional<std::string> nameOpt = name.empty() ? std::nullopt : std::optional<std::string>(name);
    db->execSqlSync(querry, serieName, year, seasonNumber, nameOpt);

    for(auto const& e :episodes)
    {
        e.insert(serieName, year, seasonNumber);
    }
}

Json::Value Season::toJson() const
{
    Json::Value j;
    j["seasonNumber"] = seasonNumber;
    j["name"] = name.empty() ? Json::Value(Json::nullValue) : Json::Value(name);
    j["episodes"] = Querry<Episode>::toJsonArr(episodes);

    return j;
}

void Season::setEpisodes(const std::vector<Episode> episodes)
{
    this->episodes = episodes;
}

Season Season::fromJson(const Json::Value& j)
{
    std::string name = j.get("name", "").asString();
    int seasonNumber = j.get("seasonNumber", 0).asInt();

    std::vector<Episode> episodes;
    for(auto const& e : j.get("episodes","[]"))
    {
        episodes.push_back(Episode::fromJson(e));
    }

    Season s(seasonNumber, name);
    s.setEpisodes(episodes);

    return s;
}

int Season::getSeasonNumber() const
{
    return seasonNumber;
}