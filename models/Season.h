#ifndef SEASON_H
#define SEASON_H

#include "Episode.h"

namespace models
{
    class Season: public Querry<Season>
    {
        friend class Querry;
    private:
        int seasonNumber;
        std::string name;
        std::vector<Episode> episodes;

        template<typename... Args>
        static std::vector<Season> select(std::string querry, Args&&... args)
        {
            std::vector<Season> seasons;
            auto results = db->execSqlSync(querry, std::forward<Args>(args)...);

            for(auto const & row : results)
            {
                seasons.push_back(Season(row["seasonnumber"].as<int>(), row["name"].isNull() ? "" : row["name"].as<std::string>()));
            }
            return seasons;
        }

        void setEpisodes(const std::vector<Episode> episodes);

    public:
        Season(int seasonNumber, std::string name);

        int getSeasonNumber() const;

        void del(std::string serieName, int year) const;
        void insert(std::string serieName, int year) const;

        Json::Value toJson() const override;
        static Season fromJson(const Json::Value& j);

        template<typename... Args>
        void selectEpisodes(std::string querry, Args&&... args)
        {
            setEpisodes(Querry<Episode>::select(querry, std::forward<Args>(args)...));
        }
    };
};
#endif