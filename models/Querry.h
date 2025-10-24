#ifndef QUERRY_H
#define QUERRY_H

#include <iostream>
#include <string.h>
#include <vector>
#include <drogon/drogon.h>
#include <drogon/orm/DbClient.h>
#include <json/json.h>
#include <chrono>
#include <utility>

namespace models{
template <typename T>
class Querry
{
public:
    inline static drogon::orm::DbClientPtr db{};

    // Ensure we have a DbClient; lazily initialize from app() if not set yet
    static drogon::orm::DbClientPtr getDb()
    {
        if (!db)
        {
            db = drogon::app().getDbClient("default");
        }
        return db;
    }

    template<typename... Args>
    static std::vector<T> select(std::string querry, Args&&... args)
    {
        return T::select(querry, std::forward<Args>(args)...);
    }

    virtual Json::Value toJson() const = 0;

    static Json::Value toJsonArr(std::vector<T> arr)
    {
        Json::Value a(Json::arrayValue);
        for(const auto &el:arr)
        {
            a.append(el.toJson());
        }

        return a;
    }

    
    static T fromJson(const Json::Value &j)
    {
        return T::fromJson(j);
    }
};
};
#endif