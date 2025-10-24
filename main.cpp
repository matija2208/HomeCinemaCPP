#include <drogon/drogon.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <json/json.h>
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>
#include <chrono>

#include "./models/Serie.h"
#include "./models/Movie.h"
#include "./models/SearchResult.h"
#include "./filters/AuthFilter.h"
#include "./utilities/FileUtility.h"
#include "./controllers/controllers_File.h"

int main(int argc, char **argv) {
    using namespace std::chrono_literals;

    std::string configPath = "./config.json";
    if (argc > 1) configPath = argv[1];
        
    try
    {
        drogon::app().loadConfigFile(configPath);
    }
    catch(const std::exception& e)
    {
        std::cout << "Failed to load config: " << e.what() << '\n';
        return 1;
    }

    // Filter types are available via DrObject; attach them to routes by name.

    drogon::app().getLoop()->queueInLoop([]()
                                        { 
                                            auto dbc = drogon::app().getDbClient("default");
                                            // Initialize DB client for all model specializations used
                                            models::Querry<models::User>::db = dbc;
                                            models::Querry<models::Serie>::db = dbc;
                                            models::Querry<models::Season>::db = dbc;
                                            models::Querry<models::Episode>::db = dbc;
                                            models::Querry<models::Movie>::db = dbc;
                                            models::Querry<models::SearchResult>::db = dbc;
                                            
                                            const Json::Value &cfg = drogon::app().getCustomConfig();
                                            models::User::setSecret(cfg["jwt_secret"].asString());
                                            std::string uploadPath = drogon::app().getUploadPath();
                                            utilities::FileUtility::setPath(uploadPath);

                                            std::cout << "Server started at port:"<<drogon::app().getListeners()[0].toPort()<<"..." << std::endl;
                                        });
    
    drogon::app().registerPreRoutingAdvice(
        [](const drogon::HttpRequestPtr& req,
        drogon::AdviceCallback&& cb,
        drogon::AdviceChainCallback&& accb) {
            // Po želji preskoči neke rute (npr. login ili statiku)
            std::string path = req->getPath();
            auto met = req->getMethod();

            // Dozvoli javni pristup za GET/HEAD na /api/files (slike/video)
            if ((met == HttpMethod::Get || met == HttpMethod::Head) && path.rfind("/api/files/", 0) == 0)
            {
                accb();
                return;
            }

            if(req->getMethod()==HttpMethod::Get 
                && path.find("auth") == std::string::npos 
                && path.find("api") == std::string::npos 
                && path.find("resources/public")==std::string::npos
            )
            {
                std::string host = req->getHeader("host"); // npr. "homecinema.servehttp.com:443"
                std::string serverName = host;
                auto pos = serverName.find(':');
                if (pos != std::string::npos) {
                    serverName = serverName.substr(0, pos); // "homecinema.servehttp.com"
                }
                HttpResponsePtr res = HttpResponse::newRedirectionResponse("https://" + serverName + "/resources/public" + req->getPath()+"?" + req->getQuery());
                cb(res);
                return;
            }

            AuthFilter f;
            f.doFilter(req, std::move(cb), std::move(accb));
        }
    );
    

    // If FileController uses DROGON_REGISTER_CONTROLLER, this line is not needed.
    // Otherwise, register an instance:
    // drogon::app().registerController(std::make_shared<controllers::FileController>());

    drogon::app()
        .run();

    return 0;
}
