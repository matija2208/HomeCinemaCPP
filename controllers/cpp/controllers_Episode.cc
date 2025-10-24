#include "../controllers_Episode.h"

using namespace controllers;

void Episode::getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);

    try{
        std::string querry = "SELECT episodename as name, episodenumber, filename FROM episodesout WHERE seriename=$1 AND year=$2 AND seasonnumber=$3 AND episodenumber=$4;";
        std::vector<models::Episode> episodes = models::Querry<models::Episode>::select(querry,
                                                                                        req->getParameter("serieName"),
                                                                                        req->getParameter("year"),
                                                                                        req->getParameter("seasonNumber"),
                                                                                        req->getParameter("episodeNumber"));
        res->setStatusCode(k200OK);
        res->setBody(episodes[0].toJson().toStyledString());
    }
    catch(const std::exception&e)
    { 
        std::cout << e.what() << std::endl;
    }
    callback(res);
}
void Episode::getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);

    try{
        std::string querry = "SELECT episodename as name, episodenumber, filename FROM episodesout WHERE seriename=$1 AND year=$2 AND seasonnumber=$3;";
        std::vector<models::Episode> episodes = models::Querry<models::Episode>::select(querry,
                                                                                        req->getParameter("serieName"),
                                                                                        req->getParameter("year"),
                                                                                        req->getParameter("seasonNumber"));
        res->setStatusCode(k200OK);
        res->setBody(models::Querry<models::Episode>::toJsonArr(episodes).toStyledString());
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
    }
    callback(res);
}

void Episode::nextEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k404NotFound, ContentType::CT_APPLICATION_JSON);

    try{
        std::string querry = std::string("select episodename AS name, filename, episodenumber, seasonNumber from episodesOut\n")
                             + "where serieName=$1 and year=$2 and (seasonNumber>$3 or (seasonNumber=$3 and episodeNumber>$4))\n"
                             + "order by seasonNumber, episodeNumber\n"
                             + "limit 1;";
        std::vector<models::Episode> episodes = models::Querry<models::Episode>::select(querry,
                                                                                        req->getParameter("name"),
                                                                                        req->getParameter("year"),
                                                                                        req->getParameter("seasonNumber"),
                                                                                        req->getParameter("episodeNumber"));
        std::vector<models::Season> seasons = models::Querry<models::Season>::select(querry,
                                                                                        req->getParameter("name"),
                                                                                        req->getParameter("year"),
                                                                                        req->getParameter("seasonNumber"),
                                                                                        req->getParameter("episodeNumber"));
        if(episodes.size()==1)
        {
            Json::Value ep = episodes[0].toJson();
            ep["episodeName"] = ep["name"];
            ep["seasonNumber"] = seasons[0].getSeasonNumber();
            res->setBody(ep.toStyledString());
            res->setStatusCode(k200OK);
        }
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
    }
    callback(res);
}


void Episode::lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k404NotFound, ContentType::CT_TEXT_PLAIN);

    try{
        std::string querry = "SELECT timeStamp FROM episodesLastWatched WHERE name = $1 and year = $2 and seasonNumber = $3 and episodeNumber = $4 AND username = $5;";
        auto results = models::Querry<models::Episode>::db->execSqlSync(querry,
                                                                                        req->getParameter("name"),
                                                                                        req->getParameter("year"),
                                                                                        req->getParameter("seasonNumber"),
                                                                                        req->getParameter("episodeNumber"),
                                                                                        req->getHeader("username"));
        if(results.size() == 1)
        {
            res->setBody(results[0]["timeStamp"].as<std::string>());
            res->setStatusCode(k200OK);
        }
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
    }
    callback(res);
}

void Episode::saveEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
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
            int seasonNumber = 0;
            Json::Value j;
            for(const auto& param : parser.getParameters())
            {
                if(param.first == "episode")
                {
                    Json::Reader reader;
                    reader.parse(param.second, j);
                }
                else if(param.first == "year")
                {
                    year = std::stoi(param.second);
                }
                else if(param.first == "seasonNumber")
                {
                    seasonNumber = std::stoi(param.second);
                }
                else if(param.first == "serieName")
                {
                    serieName = param.second;
                }
            }
            models::Episode ep = models::Episode::fromJson(j);
            std::cout<<"\033[35mParsed JSON: "<<j.toStyledString()<<"\033[0m"<<std::endl;
            for(const auto& file : parser.getFiles())
            {
                if(file.getItemName() == "file")
                {
                    auto fileName = utilities::FileUtility::saveFile(file);
                    ep.setFileName(fileName);
                    break;
                }
            }
            ep.insert(serieName, year, seasonNumber);
            res->setStatusCode(k201Created);
        }
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
        res->setBody(e.what());
    }
    callback(res);
}

void Episode::deleteEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try
    {
        std::string serieName = req->getParameter("serieName");
        int year = std::stoi(req->getParameter("year"));
        int seasonNumber = std::stoi(req->getParameter("seasonNumber"));
        int episodeNumber = std::stoi(req->getParameter("episodeNumber"));

        models::Episode episode = models::Querry<models::Episode>::select(
            "SELECT episodename as name, episodenumber, filename FROM episodesOut WHERE seriename=$1 AND year=$2 AND seasonnumber=$3 AND episodenumber=$4",
            serieName,
            year,
            seasonNumber,
            episodeNumber
        ).at(0);
        episode.del();


        res->setStatusCode(k200OK);
        res->setBody("Episode deleted successfully");
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}