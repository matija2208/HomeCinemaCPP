#include "../SearchResult.h"

using namespace models;

SearchResult::SearchResult(const std::string &name,
                        const int &year,
                        const std::string &category,
                        const std::string &type,
                        const std::string &seasonName,
                        const int &seasonNumber,
                        const std::string &episodeName,
                        const int &episodeNumber)
    :name(name),year(year),category(category),type(type),seasonName(seasonName),seasonNumber(seasonNumber),episodeNumber(episodeNumber),episodeName(episodeName)
    {}

Json::Value SearchResult::toJson() const
{
    Json::Value j;
    j["name"] = name;
    j["year"] = year;
    j["category"] = category.empty()?Json::nullValue:Json::Value(category);
    
    j["type"] = type;
    if(type == "season")
    {
        j["seasonNumber"] = seasonNumber;
        j["seasonName"] = seasonName.empty()?Json::nullValue:Json::Value(seasonName);
    }
    else if(type == "episode")
    {
        j["seasonNumber"] = seasonNumber;
        j["seasonName"] = seasonName.empty()?Json::nullValue:Json::Value(seasonName);
        j["episodeNumber"] = episodeNumber;
        j["episodeName"] = episodeName.empty()?Json::nullValue:Json::Value(episodeName);
    }

    return j;
}
SearchResult SearchResult::fromJson(const Json::Value& j)
{
    if(j["type"]=="movie" || j["type"]=="serie")
    {
        return SearchResult(j["name"].asString(), j["year"].asInt(), j["category"].asString(), j["type"].asString(), "", 0, "", 0);
    }
    else if(j["type"]=="season")
    {
        return SearchResult(j["name"].asString(), j["year"].asInt(), j["category"].asString(), j["type"].asString(), j["seasonName"].asString(), j["seasonNumber"].asInt(), "", 0);
    }
    else if(j["type"]=="episode")
    {
        return SearchResult(j["name"].asString(), j["year"].asInt(), j["category"].asString(), j["type"].asString(), j["seasonName"].asString(), j["seasonNumber"].asInt(), j["episodeName"].asString(), j["episodeNumber"].asInt());
    }
    throw new std::exception("SearchResult: FromJson: Pogresan tip!!!");
}