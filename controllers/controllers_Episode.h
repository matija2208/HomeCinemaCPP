#pragma once

#include <drogon/HttpController.h>
#include "../models/Season.h"
#include "../utilities/FileUtility.h"
using namespace drogon;

namespace controllers
{
class Episode : public drogon::HttpController<Episode>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(Episode::get, "/{2}/{1}", Get); // path is /controllers/Episode/{arg2}/{arg1}
    // METHOD_ADD(Episode::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/Episode/{arg1}/{arg2}/list
    // ADD_METHOD_TO(Episode::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(Episode::getOne,"/api/episodes/one",Get);
    ADD_METHOD_TO(Episode::getAll, "/api/episodes/all",Get);
    ADD_METHOD_TO(Episode::nextEpisode, "/api/episodes/one/nextEpisode",Get);
    ADD_METHOD_TO(Episode::lastWatched, "/api/episodes/one/lastWatched",Get);
    ADD_METHOD_TO(Episode::saveEpisode, "/api/episodes/one",Post);
    ADD_METHOD_TO(Episode::deleteEpisode, "/api/episodes/one",Delete);
    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string p2);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;
    void getOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void getAll(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void nextEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    
    void lastWatched(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void saveEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void deleteEpisode(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
};
}
