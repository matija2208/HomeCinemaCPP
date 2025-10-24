#pragma once

#include <drogon/HttpController.h>
#include "../models/SearchResult.h"
using namespace drogon;

namespace controllers
{
class Search : public drogon::HttpController<Search>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(Search::get, "/{2}/{1}", Get); // path is /controllers/Search/{arg2}/{arg1}
    // METHOD_ADD(Search::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/Search/{arg1}/{arg2}/list
    // ADD_METHOD_TO(Search::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(Search::search, "/api/search",Get);
    ADD_METHOD_TO(Search::searchAll, "/api/search/all", Get);
    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string p2);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;

    void search(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback);
    void searchAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback);
    
};
}
