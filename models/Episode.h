#ifndef EPISODE_H
#define EPISODE_H

#include "Querry.h"
#include "../utilities/FileUtility.h"
namespace models{
    class Episode: public Querry<Episode>
    {
        friend class Querry;

    private:
        int episodeNumber;
        std::string name;
        std::string fileName;
        std::string timeStamp;
        std::string lastWatched;

        template<typename... Args>
        static std::vector<Episode> select(std::string querry, Args&&... args)
        {
            std::vector<Episode> episodes;

            auto results = db->execSqlSync(querry,std::forward<Args>(args)...);

            for(auto const &row : results)
            {
                int episodeNumber = row["episodenumber"].as<int>();
                std::string name = row["name"].isNull() ? "" : row["name"].as<std::string>();
                std::string fileName = row["filename"].as<std::string>();

                Episode e(episodeNumber, name, fileName);

                try
                {
                    e.setTimeStamp(row["timestamp"].as<std::string>(), row["lastwatched"].as<std::string>());
                }
                catch (...){}
                

                episodes.push_back(e);
            }

            return episodes;
        }

    public:
        Episode(int episodeNumber, std::string name, std::string fileName);

        void del() const;
        void insert(std::string serieName, int year, int seasonNumber) const;

        void setTimeStamp(const std::string& timeStamp, const std::string& lastWatched);

        // Getter/Setter for fileName
        const std::string &getFileName() const { return fileName; }
        void setFileName(const std::string &fn) { fileName = fn; }

        Json::Value toJson() const override;
        static Episode fromJson(const Json::Value& j);

    };
};
#endif