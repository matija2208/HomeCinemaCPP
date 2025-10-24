#pragma once

#include <drogon/HttpController.h>
#include "../models/Movie.h"
#include "../utilities/FileUtility.h"

using namespace drogon;

namespace controllers
{
class Movie : public drogon::HttpController<Movie>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(Movie::get, "/{2}/{1}", Get); // path is /controllers/Movie/{arg2}/{arg1}
    // METHOD_ADD(Movie::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/Movie/{arg1}/{arg2}/list
    // ADD_METHOD_TO(Movie::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(Movie::getAll, "/api/movies/all", Get);
    ADD_METHOD_TO(Movie::getOne, "/api/movies/one", Get);
    ADD_METHOD_TO(Movie::lastWatched, "/api/movies/lastWatched", Get);
    ADD_METHOD_TO(Movie::lastWatchedOne, "/api/movies/one/lastWatched", Get);
    ADD_METHOD_TO(Movie::saveMovie, "/api/movies/", Post);
    ADD_METHOD_TO(Movie::deleteMovie, "/api/movies/one", Delete);
    METHOD_LIST_END

    void getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    
    void lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    
    void lastWatchedOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);

    void saveMovie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void deleteMovie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);    
};
}
