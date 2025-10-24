#include "../controllers_Search.h"

using namespace controllers;

// Add definition of your processing function here
void Search::search(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);

    try
    {
        std::string searchParam = req->getParameter("searchParam");

        std::string t = "%";
        for(char c : searchParam)
        {
            t += c;
            t+="%";
        }

        std::string querry = "SELECT * FROM search WHERE LOWER(searchParam) LIKE LOWER($1) ORDER BY CASE WHEN LOWER(searchParam) LIKE LOWER($2) THEN 1 WHEN LOWER(searchParam) LIKE LOWER($3) THEN 2 WHEN LOWER(searchParam) LIKE LOWER($4) THEN 3 ELSE 4 END,  SearchParam";

        std::vector<models::SearchResult> results = models::Querry<models::SearchResult>::select(querry,t,searchParam,searchParam+"%","%"+searchParam+"%");

        res->setBody(models::Querry<models::SearchResult>::toJsonArr(results).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    callback(res);
}
void Search::searchAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse(k500InternalServerError, ContentType::CT_APPLICATION_JSON);

    try
    {
        std::string searchParam = req->getParameter("searchParam");

        std::string t = "%";
        for(char c : searchParam)
        {
            t += c;
            t+="%";
        }

        std::string querry = "SELECT * FROM searchall WHERE LOWER(searchParam) LIKE LOWER($1) ORDER BY CASE WHEN LOWER(searchParam) LIKE LOWER($2) THEN 1 WHEN LOWER(searchParam) LIKE LOWER($3) THEN 2 WHEN LOWER(searchParam) LIKE LOWER($4) THEN 3 ELSE 4 END,  SearchParam";

        std::vector<models::SearchResult> results = models::Querry<models::SearchResult>::select(querry,t,searchParam,searchParam+"%","%"+searchParam+"%");

        res->setBody(models::Querry<models::SearchResult>::toJsonArr(results).toStyledString());
        res->setStatusCode(k200OK);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    callback(res);
}
    