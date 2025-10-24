#include "../controllers_Season.h"

using namespace controllers;

// Add definition of your processing function here
void Season::getAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) const
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError,ContentType::CT_TEXT_PLAIN);
        
    try
    {
        std::string querry = "SELECT seasonname AS name, seasonnumber FROM seasonsout WHERE seriename=$1 AND year=$2;";

        std::string querry1 = "select episodename as name, episodenumber, filename from episodesOut where seriename=$1 and year=$2 and seasonnumber=$3;";
        std::vector<models::Season> seasons = models::Querry<models::Season>::select(querry, req->getParameter("serieName"), req->getParameter("year"));
        for(auto& season : seasons)
        {

            season.selectEpisodes(querry1, req->getParameter("serieName"), req->getParameter("year"), season.getSeasonNumber());
        }

        res->setContentTypeString("application/json");
        res->setBody(models::Querry<models::Season>::toJsonArr(seasons).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
    
    callback(res);
}

void Season::getOne(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) const
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError,ContentType::CT_TEXT_PLAIN);
        
    try
    {
        std::string serieName = req->getParameter("serieName");
        int year = std::stoi(req->getParameter("year"));
        int seasonNumber = std::stoi(req->getParameter("seasonNumber"));
        std::cout << "\t" << serieName << "/" << year << " S" << seasonNumber << std::endl;

        std::string querry = "SELECT seasonname AS name, seasonnumber FROM seasonsout WHERE seriename=$1 AND year=$2 AND seasonnumber=$3;";

        std::string querry1 = "select episodename as name, episodenumber, filename from episodesOut where seriename=$1 and year=$2 and seasonnumber=$3;";
        std::vector<models::Season> seasons = models::Querry<models::Season>::select(querry, serieName, year, seasonNumber);
        for(auto& season : seasons)
        {

            season.selectEpisodes(querry1, serieName, year, season.getSeasonNumber());
        }

        res->setContentTypeString("application/json");
        res->setBody(seasons[0].toJson().toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
    
    callback(res);
}

void Season::lastWatched(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) const
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError,ContentType::CT_TEXT_PLAIN);
        
    try
    {
        std::string serieName = req->getParameter("name");
        int year = std::stoi(req->getParameter("year"));
        int seasonNumber = std::stoi(req->getParameter("seasonNumber"));
        std::cout << "\t" << serieName << "/" << year << " S" << seasonNumber << std::endl;

        std::string querry1 = "SELECT episodenumber, timestamp, lastwatched, episodename as name, filename FROM episodesLastWatched WHERE name = $1 and year = $2 and seasonNumber = $3 AND username = $4 ORDER BY episodeNumber;";

        std::vector<models::Episode> episodes = models::Querry<models::Episode>::select(querry1, serieName, year, seasonNumber, req->getHeader("username"));

        res->setContentTypeString("application/json");
        res->setBody(models::Querry<models::Episode>::toJsonArr(episodes).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
    
    callback(res);
}

void Season::saveSeason(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) const
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try{
        if(req->getContentType() == ContentType::CT_MULTIPART_FORM_DATA)
        {
            drogon::MultiPartParser parser;

            if(parser.parse(req) != 0)
            {
                res->setStatusCode(k400BadRequest);
                res->setBody("Error parsing multipart/form-data");
                callback(res);
                return;
            }

            std::string serieName;
            int year = 0;
            Json::Value j;
            for(const auto& param : parser.getParameters())
            {
                if(param.first == "season")
                {
                    Json::Reader reader;
                    reader.parse(param.second, j);
                }
                else if(param.first == "year")
                {
                    year = std::stoi(param.second);
                }
                else if(param.first == "serieName")
                {
                    serieName = param.second;
                }
            }

            models::Season season = models::Season::fromJson(j);

            std::cout<<"\033[35mParsed JSON: "<<j.toStyledString()<<"\033[0m"<<std::endl;

            season.insert(serieName, year);

            res->setStatusCode(k201Created);
            res->setBody("Season created successfully");
        }
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    callback(res);
}

void Season::deleteSeason(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) const
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try
    {
        std::string serieName = req->getParameter("serieName");
        int year = std::stoi(req->getParameter("year"));
        int seasonNumber = std::stoi(req->getParameter("seasonNumber"));
        std::cout << "\t" << serieName << "/" << year << " S" << seasonNumber << std::endl;

        models::Season s = models::Querry<models::Season>::select(
            "SELECT seasonnumber, seasonname as name FROM seasonsOut WHERE seriename=$1 AND year=$2 AND seasonnumber=$3;",
            serieName,
            year,
            seasonNumber)[0];

        s.selectEpisodes(
            "SELECT episodename as name, episodenumber, filename FROM episodesOut WHERE seriename=$1 AND year=$2 AND seasonnumber=$3;",
            serieName,
            year,
            seasonNumber
        );
        s.del(serieName, year);

        res->setStatusCode(k200OK);
        res->setBody("Season deleted successfully");
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    callback(res);
}
