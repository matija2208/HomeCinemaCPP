#include "../controllers_Serie.h"

using namespace controllers;

// Add definition of your processing function here

void Serie::getAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    // Schedule the task asynchronously using the event loop
    HttpResponsePtr res = HttpResponse::newHttpResponse(); 
    try
    {
        std::vector<models::Serie> series = models::Querry<models::Serie>::select("select * from seriesout");
        for(auto &ser : series)
        {
            ser.selectSeasons("select seasonname as name, seasonnumber from seasonsout where seriename = $1 and year = $2;",
                                ser.getName(), ser.getYear());

            for(auto &season : ser.getSeasons()) 
            {
                season.selectEpisodes("select episodename as name, episodenumber, filename from episodesout where seriename = $1 and year = $2 and seasonnumber = $3;",
                                        ser.getName(), ser.getYear(), season.getSeasonNumber());
            }
        }

        Json::Value j = models::Querry<models::Serie>::toJsonArr(series);
        res->setContentTypeCode(ContentType::CT_APPLICATION_JSON);
        res->setBody(j.toStyledString());
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Serie::getOne(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    // Schedule the task asynchronously using the event loop
    HttpResponsePtr res = HttpResponse::newHttpResponse(); 
    try
    {
        std::vector<models::Serie> series = models::Querry<models::Serie>::select("select * from seriesout where name = $1 and year = $2;",
                                                                                  req->getParameter("serieName"), req->getParameter("year"));
        if(series.size()!=1)
        {
            res->setStatusCode(HttpStatusCode::k500InternalServerError);
            callback(res);
            return;
        }
        auto ser = series[0];
        ser.selectSeasons("select seasonname as name, seasonnumber from seasonsout where seriename = $1 and year = $2;",
                          ser.getName(), ser.getYear());

        for (auto &season : ser.getSeasons())
        {
            season.selectEpisodes("select episodename as name, episodenumber, filename from episodesout where seriename = $1 and year = $2 and seasonnumber = $3;",
                                  ser.getName(), ser.getYear(), season.getSeasonNumber());
        }
        

        Json::Value j = ser.toJson();
        res->setContentTypeCode(ContentType::CT_APPLICATION_JSON);
        res->setBody(j.toStyledString());
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Serie::lastWatched(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    // Schedule the task asynchronously using the event loop
    HttpResponsePtr res = HttpResponse::newHttpResponse(); 
    try
    {
        std::vector<models::Serie> series = models::Querry<models::Serie>::select("SELECT name, year, category, seasonNumber, episodeNumber, fileName, posterName, timeStamp, lastWatched FROM seriesLastWatched WHERE username = $1;",req->getHeader("username"));
        for(auto &ser : series)
        {
            ser.selectSeasons("select seasonname as name, seasonnumber from seasonsout where seriename = $1 and year = $2;",
                                ser.getName(), ser.getYear());

            for(auto &season : ser.getSeasons()) 
            {
                season.selectEpisodes("select episodename as name, episodenumber, filename from episodesout where seriename = $1 and year = $2 and seasonnumber = $3;",
                                        ser.getName(), ser.getYear(), season.getSeasonNumber());
            }
        }

        Json::Value j = models::Querry<models::Serie>::toJsonArr(series);
        res->setContentTypeCode(ContentType::CT_APPLICATION_JSON);
        res->setBody(j.toStyledString());
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Serie::lastWatchedOne(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    // Schedule the task asynchronously using the event loop
    HttpResponsePtr res = HttpResponse::newHttpResponse(); 
    try
    {
        std::vector<models::Serie> series = models::Querry<models::Serie>::select("SELECT name, year, category, seasonNumber, episodeNumber, fileName, posterName, timeStamp, lastWatched FROM seriesLastWatched WHERE username = $1 AND name = $2 AND year = $3;",
                                                                                  req->getHeader("username"),
                                                                                  req->getParameter("name"), req->getParameter("year"));
        if(series.size()!=1)
        {
            res->setStatusCode(HttpStatusCode::k500InternalServerError);
            callback(res);
            return;
        }
        auto ser = series[0];
        ser.selectSeasons("select seasonname as name, seasonnumber from seasonsout where seriename = $1 and year = $2;",
                          ser.getName(), ser.getYear());

        for (auto &season : ser.getSeasons())
        {
            season.selectEpisodes("select episodename as name, episodenumber, filename from episodesout where seriename = $1 and year = $2 and seasonnumber = $3;",
                                  ser.getName(), ser.getYear(), season.getSeasonNumber());
        }
        

        Json::Value j = ser.toJson();
        res->setContentTypeCode(ContentType::CT_APPLICATION_JSON);
        res->setBody(j.toStyledString());
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Serie::saveSerie(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(HttpStatusCode::k500InternalServerError, ContentType::CT_APPLICATION_JSON);
    try
    {
        if(req->getContentType()==ContentType::CT_MULTIPART_FORM_DATA)
        {
            drogon::MultiPartParser parser;
            if(parser.parse(req) != 0)
            {
                res->setStatusCode(HttpStatusCode::k400BadRequest);
                res->setBody("Invalid multipart form data");
                callback(res);
                return;
            }
            
            auto paramOpt = parser.getOptionalParameter<std::string>("serie");
            if(!paramOpt.has_value())
            {
                res->setStatusCode(HttpStatusCode::k400BadRequest);
                res->setBody("Missing 'serie' parameter");
                callback(res);
                return;
            }

            Json::Reader reader;
            Json::Value j;
            reader.parse(paramOpt.value(), j);
            models::Serie serie = models::Serie::fromJson(j);

            for(auto& file : parser.getFiles())
            {
                if(file.getItemName()=="poster")
                {
                    std::string posterName = utilities::FileUtility::saveFile(file);
                    serie.setPosterName(posterName);
                }
            }

            serie.insert();
            res->setStatusCode(k201Created);
        }
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Serie::deleteSerie(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse(HttpStatusCode::k500InternalServerError, ContentType::CT_APPLICATION_JSON);
    try
    {
        std::string name = req->getParameter("serieName");
        int year = std::stoi(req->getParameter("year"));

        models::Serie serie = models::Querry<models::Serie>::select("select * from seriesout where name = $1 and year = $2;",
                                                                                  name, year)[0];

        serie.selectSeasons("select seasonname as name, seasonnumber from seasonsout where seriename = $1 and year = $2;",
                          serie.getName(), serie.getYear());

        for (auto &season : serie.getSeasons())
        {
            season.selectEpisodes("select episodename as name, episodenumber, filename from episodesout where seriename = $1 and year = $2 and seasonnumber = $3;",
                                  serie.getName(), serie.getYear(), season.getSeasonNumber());
        }

        serie.del();

        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << '\n';
    }
    callback(res);
}