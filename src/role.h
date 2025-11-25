#pragma once
#include <string>
#include <optional>
#include <mysqlx/xdevapi.h>

struct Role {
    int id;
    std::string name;
};

// CRUD operations
bool createRole(mysqlx::Session& session, const std::string& name);
std::optional<Role> getRoleById(mysqlx::Session& session, int id);
bool updateRole(mysqlx::Session& session, int id, const std::string& name);
bool deleteRole(mysqlx::Session& session, int id);
