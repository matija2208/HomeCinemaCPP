#include "../Movie.h"

using namespace models;


Movie::Movie(const std::string &name, const int year, const std::string &category, const std::string &fileName, const std::string &posterName)
    :name(name),year(year),category(category),fileName(fileName),posterName(posterName),timeStamp(""),lastWatched("")
{}

void Movie::del()
{
    utilities::FileUtility::deleteFile(fileName);
    if(posterName!="")
        utilities::FileUtility::deleteFile(posterName);

    std::string querry = "DELETE FROM movies WHERE name = $1 AND year = $2";
    db->execSqlSync(querry, name, year);
}
void Movie::insert()
{
    db->execSqlSync("INSERT INTO files(filename,fileextension) VALUES(NULLIF($1,''),NULLIF($2,''))", fileName.substr(0, fileName.find_last_of('.')), fileName.substr(fileName.find_last_of('.') + 1, fileName.size()));
    
    if(posterName!="")
        db->execSqlSync("INSERT INTO files(filename,fileextension) VALUES(NULLIF($1,''),NULLIF($2,''))", posterName.substr(0, posterName.find_last_of('.')), posterName.substr(posterName.find_last_of('.') + 1, posterName.size()));
    
    // Use SELECT function call with parameters; avoid PERFORM string (no bind inside DO/PERFORM)
    std::string querry = "SELECT public.insertmovie(NULLIF($1,''), NULLIF($2,0), NULLIF($3,''), NULLIF($4,''), NULLIF($5,''))";
    std::optional<std::string> catOpt = category.empty() ? std::nullopt : std::optional<std::string>(category);
    std::optional<std::string> posterOpt = posterName.empty() ? std::nullopt : std::optional<std::string>(posterName.substr(0, posterName.find_last_of('.')));
    db->execSqlSync(querry, name, year, catOpt, fileName.substr(0, fileName.find_last_of('.')), posterOpt);
}

Json::Value Movie::toJson() const 
{
    Json::Value v;
    v["name"] = name;
    v["year"] = year;
    v["fileName"] = fileName;
    v["posterName"] = posterName.empty() ? Json::Value(Json::nullValue) : posterName;
    v["category"] = category.empty() ? Json::Value(Json::nullValue) : category;

    if(!timeStamp.empty())
    {
        v["timeStamp"] = timeStamp;
        v["lastWatched"] = lastWatched;
    }
    return v;
}
Movie Movie::fromJson(const Json::Value &j)
{
    std::string name = j.get("name","").asString();
    int year = j.get("year",0).asInt();
    std::string category= j.get("category","").asString();
    std::string posterName = j.get("posterName","").asString();
    std::string fileName = j.get("fileName","").asString();

    return Movie(name, year, category, fileName, posterName);
}

void Movie::setLastWatched(std::string timeStamp, std::string lastWatched)
{
    this->lastWatched = lastWatched;
    this->timeStamp = timeStamp;
}