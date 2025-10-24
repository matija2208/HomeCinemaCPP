#include "../Episode.h"

#include <optional>

using namespace models;

Episode::Episode(int episodeNumber, std::string name, std::string fileName)
    :episodeNumber(episodeNumber),name(name),fileName(fileName),timeStamp(""),lastWatched("")
{}

void Episode::del() const
{
    utilities::FileUtility::deleteFile(fileName);
    std::string querry = "DELETE FROM episodes WHERE fileid = (select id from files where filename = $1);";
    db->execSqlSync(querry, fileName.substr(0, fileName.find_last_of('.')));
}

void Episode::insert(std::string serieName, int year, int seasonNumber) const
{
    db->execSqlSync("INSERT INTO files(filename,fileextension) VALUES(NULLIF($1,''),NULLIF($2,''))", fileName.substr(0, fileName.find_last_of('.')), fileName.substr(fileName.find_last_of('.') + 1, fileName.size()));

    std::string querry = "SELECT public.insertepisode(NULLIF($1,''), NULLIF($2,0), NULLIF($3,0), NULLIF($4,0), NULLIF($5,''), NULLIF($6,''))";
    std::optional<std::string> optName = name.empty() ? std::nullopt : std::optional<std::string>(name);
    db->execSqlSync(querry, serieName, year, seasonNumber, episodeNumber, optName, fileName.substr(0, fileName.find_last_of('.')));
}

Json::Value Episode::toJson() const
{
    Json::Value j;

    j["name"] = name.empty() ? Json::Value(Json::nullValue) : Json::Value(name);
    j["fileName"] = fileName;
    j["episodeNumber"] = episodeNumber;

    if(!timeStamp.empty())
    {
        j["timeStamp"] = timeStamp;
        j["lastWatched"] = lastWatched;
    }

    return j;
}
Episode Episode::fromJson(const Json::Value& j)
{
    std::string name = j.get("name", "").asString();
    std::string fileName = j.get("fileName", "").asString();
    int episodeNumber = j.get("episodeNumber", 0).asInt();

    Episode e(episodeNumber, name, fileName);

    if(!j.get("timeStamp","").empty())
    {
        e.setTimeStamp(j.get("timeStamp", "").asString(), j.get("lastWatched", "").asString());
    }

    return e;
}

void Episode::setTimeStamp(const std::string& timeStamp, const std::string& lastWatched)
{
    this->timeStamp = timeStamp;
    this->lastWatched = lastWatched;
}