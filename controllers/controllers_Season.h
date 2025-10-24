#pragma once

#include <drogon/HttpController.h>
#include "../models/Season.h"
#include "../utilities/FileUtility.h"

using namespace drogon;

namespace controllers
{
class Season : public drogon::HttpController<Season>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(Season::get, "/{2}/{1}", Get); // path is /controllers/Season/{arg2}/{arg1}
    // METHOD_ADD(Season::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/Season/{arg1}/{arg2}/list
    // ADD_METHOD_TO(Season::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(Season::getAll,"/api/seasons/all",Get);
    ADD_METHOD_TO(Season::getOne, "/api/seasons/one", Get);
    ADD_METHOD_TO(Season::lastWatched, "/api/seasons/one/lastWatched", Get);
    ADD_METHOD_TO(Season::saveSeason, "/api/seasons/one", Post);
    ADD_METHOD_TO(Season::deleteSeason, "/api/seasons/one", Delete);
    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string p2);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;

    void getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback) const;
    void getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback) const;
    void lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback) const;
    void saveSeason(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback) const;
    void deleteSeason(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback) const;
};
}
