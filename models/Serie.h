#ifndef SERIE_H
#define SERIE_H

#include "Season.h"

namespace models
{
    class Serie : public Querry<Serie>
    {
        friend class Querry;

    private:
        std::string name;
        int year;
        std::string category;
        std::string posterName;
        std::vector<Season> seasons;
        int episodeNumber;
        int seasonNumber;
        std::string lastWatched;
        std::string timeStamp;

        template<typename... Args>
        static std::vector<Serie> select(std::string querry, Args&&... args)
        {
            try
            {
                std::vector<Serie> series;
                auto results = db->execSqlSync(querry, std::forward<Args>(args)...);

                for(auto const & row : results)
                {
                    std::string name = row["name"].as<std::string>();
                    int year = row["year"].as<int>();
                    std::string category = row["category"].isNull()?"":row["category"].as<std::string>();
                    std::string posterName = row["postername"].isNull()?"":row["postername"].as<std::string>();
                    Serie s(name, year, category, posterName);

                    try
                    {
                        s.setLastWatched(row["episodenumber"].as<int>(), row["seasonnumber"].as<int>(), row["timestamp"].as<std::string>(), row["lastWatched"].as<std::string>());
                    }
                    catch(...)
                    {}

                    series.push_back(s);
                }
                return series;
            }
            catch(const std::exception& e)
            {
                throw e;
            }
        }

        void setSeasons(const std::vector<Season>& seasons);

    public:
        Serie(std::string name, int year, std::string category, std::string posterName);

        void del() const;
        void insert() const;

        Json::Value toJson() const override;
        static Serie fromJson(const Json::Value& j);

        std::vector<Season> &getSeasons();

        template<typename... Args>
        void selectSeasons(std::string querry, Args&&... args)
        {
            setSeasons(Querry<Season>::select(querry, std::forward<Args>(args)...));
        }

        void setLastWatched(const int &episodeNumber,
                            const int &seasonNumber,
                            const std::string &timeStamp,
                            const std::string &lastWatched);

        std::string getName() const;
        int getYear() const;
        // Getter/Setter for posterName
        const std::string &getPosterName() const { return posterName; }
        void setPosterName(const std::string &pn) { posterName = pn; }
    };
};

#endif