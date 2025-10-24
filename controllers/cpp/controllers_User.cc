#include "../controllers_User.h"

using namespace controllers;

void User::getAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse();
    try
    {
        std::vector<models::User> users = models::Querry<models::User>::select("SELECT * FROM users");

        res->setContentTypeCode(ContentType::CT_APPLICATION_JSON);
        res->setBody(models::Querry<models::User>::toJsonArr(users).toStyledString());
        res->setStatusCode(drogon::HttpStatusCode::k200OK);
    }
    catch(std::exception& e)
    {
        std::cout << "Error in /api/users/all: " << e.what() << "\n";
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
    }
    callback(res);
}

void User::login(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr&)>&&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse();

    try
    {
        std::string username = req->getParameter("username");
        std::string password = req->getParameter("password");

        models::User pok(username, password);

        std::vector<models::User> users = models::Querry<models::User>::select("SELECT name, password FROM users WHERE name = $1;", username);
        if(users.size()==1)
        {
            if(users[0]==pok)
            {
                Cookie c("jwt", users[0].getJWT());
                c.setHttpOnly(true);
                c.setMaxAge(86400);
                c.setSameSite(Cookie::SameSite::kLax);
                c.setPath("/");
                res->addCookie(c);
                res->setContentTypeCode(ContentType::CT_TEXT_HTML);
                res->setBody("<!DOCTYPE html><html><head></head><body style='background-color: #446;'><script>location.href='https://homecinema.servehttp.com'</script></body></html>");
                res->setStatusCode(HttpStatusCode::k200OK);
            }
            else
            {
                res->setContentTypeCode(ContentType::CT_TEXT_HTML);
                res->setBody("<!DOCTYPE html><html><head></head><body style='background-color: #446;'><script>location.href='https://homecinema.servehttp.com/login?error=Invalid username&username=" + username + "&password=" + password + "'</script></body></html>");
                res->setStatusCode(HttpStatusCode::k401Unauthorized);
            }
        }
        else
        {
            res->setContentTypeCode(ContentType::CT_TEXT_HTML);
            res->setBody("<!DOCTYPE html><html><head></head><body style='background-color: #446;'><script>location.href='https://homecinema.servehttp.com/login?error=Invalid username&username=" + username + "&password=" + password + "'</script></body></html>");
            res->setStatusCode(HttpStatusCode::k401Unauthorized);
        }
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';

        res->setContentTypeCode(ContentType::CT_TEXT_HTML);
        res->setBody("<!DOCTYPE html><html><head></head><body style='background-color: #446;'><script>location.href='https://homecinema.servehttp.com/login?error=" + std::string(e.what()) + "&username=" + req->getParameter("username") + "&password=" + req->getParameter("password") + "'</script></body></html>");
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
    }
    callback(res);
}

void User::check(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse();
    res->setStatusCode(HttpStatusCode::k400BadRequest);
    try
    {
        std::string c = req->getCookie("jwt");
        auto token = jwt::decode(jwt::string_view(c),jwt::params::algorithms({"HS256"}),jwt::params::secret(models::User::secret()),jwt::params::verify(true));

        std::string username = token.payload().get_claim_value<std::string>("sub");

        std::vector<models::User> users = models::Querry<models::User>::select("SELECT name, password FROM users WHERE name = $1;", username);

        if(users.size()==1)
        {
            res->setStatusCode(HttpStatusCode::k200OK);
        }
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
    callback(res);
}
void User::reg(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    HttpResponsePtr res = HttpResponse::newHttpResponse();
    res->setStatusCode(HttpStatusCode::k100Continue);
    try
    {
        models::User u = models::User::fromJson(*req->getJsonObject());
        u.insert();
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << std::endl;
    }
    callback(res);
}
void User::logout(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse();
    Cookie c("jwt", "");
    c.setHttpOnly(true);
    c.setMaxAge(0);
    c.setSameSite(Cookie::SameSite::kLax);
    c.setPath("/");
    res->addCookie(c);
    res->setContentTypeCode(ContentType::CT_TEXT_HTML);
    res->setBody("<!DOCTYPE html><html><head></head><body style='background-color: #446;'><script>location.href='https://homecinema.servehttp.com'</script></body></html>");
    res->setStatusCode(HttpStatusCode::k200OK);
    callback(res);
}
void User::deleteOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto res = HttpResponse::newHttpResponse();
    res->setStatusCode(HttpStatusCode::k100Continue);
    try
    {
        models::User u(req->getParameter("username"),"");
        u.del();
        res->setStatusCode(HttpStatusCode::k200OK);
    }
    catch(const std::exception& e)
    {
        res->setStatusCode(HttpStatusCode::k500InternalServerError);
        std::cout << e.what() << std::endl;
    }
    callback(res);
}


// Add definition of your processing function here
