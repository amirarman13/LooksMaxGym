#pragma once
#include <string>
#include <mysqlx/xdevapi.h>

struct Admin {
    int admin_ID;
    std::string username;
    std::string password;

    // CRUD operations
    static bool exists(mysqlx::Session& session, const std::string& username);
    static void create(mysqlx::Session& session, const std::string& username, const std::string& password);
    static Admin getByUsername(mysqlx::Session& session, const std::string& username);
    static void updatePassword(mysqlx::Session& session, int admin_ID, const std::string& newPassword);
    static void remove(mysqlx::Session& session, int admin_ID);
};
