#pragma once
#include <string>
#include <optional>
#include <mysqlx/xdevapi.h>

struct User {
    int id;
    std::string username;
    std::string password_hash;
    int role_id;
    std::optional<std::string> deleted_at;
};

// CRUD operations
bool createUser(mysqlx::Session& session, const std::string& username, const std::string& password_plain, int role_id);
std::optional<User> getUserById(mysqlx::Session& session, int id);
bool updateUser(mysqlx::Session& session, int id, const std::string& username, int role_id);
bool softDeleteUser(mysqlx::Session& session, int id);
