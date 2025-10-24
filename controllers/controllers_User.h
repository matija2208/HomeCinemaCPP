#pragma once

#include <drogon/HttpController.h>
#include "../models/User.h"

using namespace drogon;

namespace controllers
{
class User : public drogon::HttpController<User>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(User::get, "/{2}/{1}", Get); // path is /controllers/User/{arg2}/{arg1}
    // METHOD_ADD(User::your_method_name, "/{1}/{2}/list", Get); // path is /controllers/User/{arg1}/{arg2}/list
    ADD_METHOD_TO(User::getAll, "/auth/all", Get); // path is /absolute/path/{arg1}/{arg2}/list
    ADD_METHOD_TO(User::deleteOne, "/auth/one", HttpMethod::Delete);
    ADD_METHOD_TO(User::login, "/auth/login", Post);
    ADD_METHOD_TO(User::check, "/auth/check", Get);
    ADD_METHOD_TO(User::logout, "/auth/logout", Post);
    ADD_METHOD_TO(User::reg, "/auth/register", Post);
    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    void getAll(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback);
    void login(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void check(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void reg(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void logout(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    void deleteOne(const HttpRequestPtr &req, std::function<void(const HttpResponsePtr &)> &&callback);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;
};
}
