#pragma once

#include <drogon/HttpController.h>
#include "../models/Serie.h"
#include "../utilities/FileUtility.h"
using namespace drogon;

namespace controllers
{
class Serie : public drogon::HttpController<Serie>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(Serie::get, "/{2}/{1}", Get); // path is /controllers/Serie/{arg2}/{arg1}
    // METHOD_ADD(Serie::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/Serie/{arg1}/{arg2}/list
    // ADD_METHOD_TO(Serie::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(Serie::getAll, "/api/series/all", Get);
    ADD_METHOD_TO(Serie::getOne, "/api/series/one",Get);
    ADD_METHOD_TO(Serie::lastWatched, "/api/series/lastWatched", Get);
    ADD_METHOD_TO(Serie::lastWatchedOne, "/api/series/one/lastWatched", Get);
    ADD_METHOD_TO(Serie::saveSerie, "/api/series/one", Post);
    ADD_METHOD_TO(Serie::deleteSerie, "/api/series/one", Delete);
    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string p2);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;
    void getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    
    void lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    
    void lastWatchedOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);

    void saveSerie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);

    void deleteSerie(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
};
}
