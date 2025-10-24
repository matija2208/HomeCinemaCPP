#ifndef SEARCHRESULT_H
#define SEARCHRESULT_H

#include "Querry.h"

namespace models{
    class SearchResult : public Querry<SearchResult>
    {
        friend class Querry;

    private:
        std::string name;
        int year;
        std::string category;
        std::string type;

        int seasonNumber;
        std::string seasonName;
        int episodeNumber;
        std::string episodeName;

        template <typename... Args>
        static std::vector<SearchResult> select(std::string querry, Args &&...args)
        {
            std::vector<SearchResult> r;
            auto results = db->execSqlSync(querry, std::forward<Args>(args)...);

            for(auto const & row : results)
            {
                std::string type = row["type"].as<std::string>();
                std::string name = row["name"].as<std::string>();
                int year = row["year"].as<int>();
                std::string category = row["category"].isNull()?"":row["category"].as<std::string>();

                std::string seasonName = row["seasonname"].isNull()?"":row["seasonname"].as<std::string>();
                int seasonNumber = row["seasonnumber"].isNull()?0:row["seasonnumber"].as<int>();
                int episodeNumber = row["episodenumber"].isNull()?0:row["episodenumber"].as<int>();
                std::string episodeName = row["episodename"].isNull()?"":row["episodename"].as<std::string>();

                r.push_back(SearchResult(name,year,category,type,seasonName,seasonNumber,episodeName,episodeNumber));
            }
            return r;
        }

    public:
        SearchResult(const std::string &name,
                     const int &year,
                     const std::string &category,
                     const std::string &type,
                     const std::string &seasonName,
                     const int &seasonNumber,
                     const std::string &episodeName,
                     const int &episodeNumber);

        Json::Value toJson() const override;
        static SearchResult fromJson(const Json::Value& j);
    };
};
#endif