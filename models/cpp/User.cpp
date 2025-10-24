#include "../User.h"
#include <chrono>

namespace models{

// Define static members
std::string User::key{}; // JWT secret; set once via setSecret
bool User::t = false;

User::User(std::string name, std::string password) : 
    name(name),
    password(password)
{
}

void User::del()
{
    std::string querry = "DELETE FROM users WHERE name = $1;";

    db->execSqlSync(querry, name);
}
  

void User::insert(){
    std::string querry = "INSERT INTO users(name,password) VALUES(NULLIF($1,''),NULLIF($2,''));";
    Botan::AutoSeeded_RNG rng;
    db->execSqlSync(querry, name, Botan::generate_bcrypt(password,rng,10));
    // db->execSqlAsyncFuture(querry, name, password);
}

Json::Value User::toJson() const
{
    Json::Value obj;
    obj["name"] = name;

    return obj;
}

User User::fromJson(const Json::Value& j)
{
    return User(j.get("name", "").asString(), 
                j.get("password", "").asString());
}

bool User::operator==(const User &a) const
{
    return name == a.name && (password == a.password || 
                              Botan::check_bcrypt(password,a.password)||
                              Botan::check_bcrypt(a.password,password));
    // return name == a.name && password == a.password;
}

std::string User::getJWT() const
{
    using namespace jwt::params;
    const auto issued = std::chrono::system_clock::now();
    const auto expires = issued + std::chrono::hours(24);

    jwt::jwt_object token(
        jwt::params::algorithm("hs256"),
        jwt::params::secret(models::User::secret())
    );

    token.add_claim("sub", name);
    token.add_claim("iss", "HomeCinema");
    const auto issued_time = std::chrono::system_clock::to_time_t(issued);
    const auto expires_time = std::chrono::system_clock::to_time_t(expires);

    token.add_claim("iat", static_cast<int64_t>(issued_time));
    token.add_claim("exp", static_cast<int64_t>(expires_time));

    return token.signature();
}
const std::string &models::User::secret() { return User::key; }
void User::setSecret(const std::string& secret)
{
    if(!t)
    {
        t = true;
        key = secret;
    }
}
};



