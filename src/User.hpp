#pragma once

#include <string>
#include "Utils.hpp"

class User
{
    std::string username;
    std::string passwordHash;
    bool isAdmin;

public:
    User() : isAdmin(false) {}
    User(std::string username, std::string passwordHash, bool isAdmin)
        : username(std::move(username)), passwordHash(std::move(passwordHash)), isAdmin(isAdmin) {}

    const std::string &getUsername() const { return username; }
    const std::string &getPasswordHash() const { return passwordHash; }
    bool getIsAdmin() const { return isAdmin; }

    void setPasswordHash(const std::string &hash) { passwordHash = hash; }
    void setIsAdmin(bool admin) { isAdmin = admin; }

    std::string serializeCsv() const
    {
        return username + "," + passwordHash + "," + (isAdmin ? "1" : "0");
    }

    static User fromCsv(const std::string &line)
    {
        auto pos1 = line.find(',');
        auto pos2 = line.find(',', pos1 + 1);
        User u;
        u.username = line.substr(0, pos1);
        u.passwordHash = line.substr(pos1 + 1, pos2 - pos1 - 1);
        u.isAdmin = (line.substr(pos2 + 1) == "1");
        return u;
    }
};