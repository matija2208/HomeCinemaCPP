#ifndef USER_H
#define USER_H

#include "Querry.h"
#include <botan/auto_rng.h>
#include <botan/bcrypt.h>
#include <jwt/jwt.hpp>

namespace models{

class User:public Querry<User>
{
    friend class Querry;
private:
    static std::string key;
    static bool t;

    std::string name;
    std::string password;
    template<typename... Args>
    static std::vector<User> select(std::string querry,Args&&... args)
    {
        std::vector<User> korisnici;

        auto results = db->execSqlSync(querry,std::forward<Args>(args)...);

        for(auto const &row : results)
        {
            korisnici.push_back(User(row["name"].as<std::string>(),
                                    row["password"].as<std::string>()));
        }

        return korisnici;
    }
public:
    User(std::string name, std::string password);

    void del();
    void insert();

    Json::Value toJson() const override;
    static User fromJson(const Json::Value& j);

    bool operator==(const User &a) const;

    std::string getJWT() const;

    // Expose JWT secret for verification in filters (read-only)
    static const std::string &secret();
    static void setSecret(const std::string &);
};
};
#endif