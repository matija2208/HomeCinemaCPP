/**
 *
 *  AuthFilter.cc
 *
 */

#include "../AuthFilter.h"

using namespace drogon;

void AuthFilter::doFilter(const HttpRequestPtr &req,
                         FilterCallback &&fcb,
                         FilterChainCallback &&fccb)
{
    std::string path = req->getPath();

    std::string c = req->getCookie("jwt");
    std::cout << "\033[33m[AuthFilter] jwt cookie: " << (c.empty() ? "<none>" : c) << "\033[31m"<<std::endl;
    std::cout <<req->getMethodString()<<" \033[32m"<< req->getPath() <<"\033[34m?"<<req->getQuery()<<"\033[0m"<< std::endl;

    if(path.find("login") != std::string::npos 
        || path.find("favicon.ico")!=std::string::npos 
        || path.find("auth/check")!=std::string::npos)
    {
        fccb();
        return;
    }



    try{
        bool t = false;
        auto token = jwt::decode(jwt::string_view(c),jwt::params::algorithms({"HS256"}),jwt::params::secret(models::User::secret()),jwt::params::verify(true));

        std::string username = token.payload().get_claim_value<std::string>("sub");

        std::vector<models::User> users = models::Querry<models::User>::select("SELECT name, password FROM users WHERE name = $1;", username);

        if(users.size()==1)
        {
            req->addHeader("username", username);
            // Proceed with the filter chain; FilterChainCallback does not accept a response callback here.
            fccb();
            return;
        }
        
        
        if(req->getMethod()==HttpMethod::Get && path.find("api")==std::string::npos)
        {
            std::string host = req->getHeader("host"); // npr. "homecinema.servehttp.com:443"
            std::string serverName = host;
            auto pos = serverName.find(':');
            if (pos != std::string::npos) {
                serverName = serverName.substr(0, pos); // "homecinema.servehttp.com"
            }
            auto res = HttpResponse::newRedirectionResponse("https://" + serverName + "/login/");
            fcb(res);
            return;
        }
        auto res = drogon::HttpResponse::newHttpResponse();
        res->setStatusCode(k401Unauthorized);
        fcb(res);
    }
    catch(const std::exception&e)
    {
        if(req->getMethod()==HttpMethod::Get && path.find("api")==std::string::npos)
        {
            std::string host = req->getHeader("host"); // npr. "homecinema.servehttp.com:443"
            std::string serverName = host;
            auto pos = serverName.find(':');
            if (pos != std::string::npos) {
                serverName = serverName.substr(0, pos); // "homecinema.servehttp.com"
            }
            auto res = HttpResponse::newRedirectionResponse("https://" + serverName + "/login/");
            fcb(res);
            return;
        }
        auto res = drogon::HttpResponse::newHttpResponse();
        res->setStatusCode(k401Unauthorized);
        fcb(res);
    }
}
