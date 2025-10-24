#include "../controllers_Movie.h"
#include <drogon/MultiPart.h>
#include <optional>

using namespace controllers;

void Movie::getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);
    try
    {
        std::string querry = "SELECT * FROM moviesOut";

        std::vector<models::Movie> movies = models::Querry<models::Movie>::select(querry);

        res->setBody(models::Querry<models::Movie>::toJsonArr(movies).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    callback(res);
}
void Movie::getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k404NotFound, ContentType::CT_APPLICATION_JSON);
    try
    {
        std::string querry = "SELECT * FROM moviesOut WHERE name=$1 AND year=$2";

        std::vector<models::Movie> movies = models::Querry<models::Movie>::select(querry,req->getParameter("name"),req->getParameter("year"));

        if(movies.size()!=1)
        {
            callback(res);
            return;
        }

        res->setBody(movies[0].toJson().toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    callback(res);
}


void Movie::lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);
    try
    {
        std::string querry = "SELECT movieName as name, year, fileName, posterName, category, timeStamp, lastWatched FROM lastWatchedMoviesOut WHERE username = $1;";

        std::vector<models::Movie> movies = models::Querry<models::Movie>::select(querry, req->getHeader("username"));

        res->setBody(models::Querry<models::Movie>::toJsonArr(movies).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    callback(res);
}
    
void Movie::lastWatchedOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k404NotFound, ContentType::CT_APPLICATION_JSON);
    try
    {
        std::string querry = "SELECT movieName as name, year, fileName, posterName, category, timeStamp, lastWatched FROM lastWatchedMoviesOut WHERE username = $3 AND movieName = $1 AND year = $2;";

        std::vector<models::Movie> movies = models::Querry<models::Movie>::select(querry,req->getParameter("name"),req->getParameter("year"),req->getHeader("username"));

        if(movies.size()!=1)
        {
            callback(res);
            return;
        }

        res->setBody(movies[0].toJson().toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    callback(res);
}

void Movie::saveMovie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try
    {
        // Ako je multipart/form-data, parsiraj uploadovane fajlove
        if (req->getContentType() == ContentType::CT_MULTIPART_FORM_DATA)
        {
            
            drogon::MultiPartParser parser;

            if (parser.parse(req) != 0)
            {
                res->setStatusCode(k400BadRequest);
                res->setBody("Invalid multipart form data");
                callback(res);
                return;
            }
            Json::Value j;
            // getOptionalParameter returns std::optional<std::string>; check and extract value
            std::optional<std::string> movieParamOpt = parser.getOptionalParameter<std::string>("movie");
            if(!movieParamOpt.has_value())
            {
                res->setStatusCode(k400BadRequest);
                res->setBody("Missing 'movie' parameter");
                callback(res);
                return;
            }
            std::string movieParam = *movieParamOpt;
            Json::Reader().parse(movieParam, j);
            std::cout<<"\033[35mParsed JSON: "<<j.toStyledString()<<"\033[0m"<<std::endl;
            models::Movie movie = models::Movie::fromJson(j);

            const auto &files = parser.getFiles();
            for(const auto& file : files)
            {
                if(file.getItemName() == "file")
                {
                    std::string savedFileName = utilities::FileUtility::saveFile(file);
                    movie.setFileName(savedFileName);
                }
                else if(file.getItemName() == "poster")
                {
                    std::string savedPosterName = utilities::FileUtility::saveFile(file);
                    movie.setPosterName(savedPosterName);
                }
            }
            movie.insert();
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

void Movie::deleteMovie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_TEXT_PLAIN);

    try
    {
        std::string name = req->getParameter("name");
        int year = std::stoi(req->getParameter("year"));

        models::Movie movie = models::Querry<models::Movie>::select(
            "SELECT * FROM moviesOut WHERE name=$1 AND year=$2",
            name,
            year
        ).at(0);
        
        movie.del();

        res->setStatusCode(k200OK);
    }
    catch(const std::exception&e)
    {
        std::cout << e.what() << std::endl;
        res->setBody(e.what());
    }

    callback(res);
}