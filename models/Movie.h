#ifndef MOVIE_H
#define MOVIE_H

#include "Querry.h"
#include "../utilities/FileUtility.h"

namespace models{
    class Movie: public Querry<Movie>
    {
        friend class Querry;

    private:
        std::string name;
        int year;
        std::string category;
        std::string posterName;
        std::string fileName;
        std::string lastWatched;
        std::string timeStamp;

        template<typename... Args>
        static std::vector<Movie> select(std::string querry,Args&&... args)
        {
            std::vector<Movie> filmovi;

            auto results = db->execSqlSync(querry,std::forward<Args>(args)...);

            for(auto const &row : results)
            {
                std::string name=row["name"].as<std::string>();
                int year=row["year"].as<int>();
                    std::string category = row["category"].isNull() ? "" : row["category"].as<std::string>();
                    std::string posterName = row["posterName"].isNull() ? "" : row["posterName"].as<std::string>();
                std::string fileName=row["fileName"].as<std::string>();
                Movie m(name, year, category, fileName, posterName);

                try{
                    m.setLastWatched(row["timestamp"].as<std::string>(), row["lastWatched"].as<std::string>());
                }
                catch(...)
                {}
                filmovi.push_back(m);
            }

            return filmovi;
        }
    public:
       Movie(const std::string &name, const int year, const std::string &category, const std::string &fileName, const std::string &posterName);
    
        void del();
        void insert();
        void setLastWatched(std::string timeStamp, std::string lastWatched);
        // Getters/Setters for fileName and posterName
        const std::string &getFileName() const { return fileName; }
        const std::string &getPosterName() const { return posterName; }
        void setFileName(const std::string &fn) { fileName = fn; }
        void setPosterName(const std::string &pn) { posterName = pn; }
        Json::Value toJson() const override;
        static Movie fromJson(const Json::Value& j);

    };
};

#endif