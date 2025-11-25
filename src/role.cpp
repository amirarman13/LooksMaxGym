#include "role.h"
#include <iostream>

bool createRole(mysqlx::Session& session, const std::string& name) {
    try {
        session.startTransaction();
        session.sql("INSERT INTO role (name) VALUES (?)")
            .bind(name).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Create role error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

std::optional<Role> getRoleById(mysqlx::Session& session, int id) {
    try {
        auto result = session.sql("SELECT id, name FROM role WHERE id = ?")
            .bind(id).execute();
        auto row = result.fetchOne();
        if (!row) return std::nullopt;
        Role role { row[0].get<int>(), row[1].get<std::string>() };
        return role;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Get role error: " << err.what() << std::endl;
        return std::nullopt;
    }
}

bool updateRole(mysqlx::Session& session, int id, const std::string& name) {
    try {
        session.startTransaction();
        session.sql("UPDATE role SET name = ? WHERE id = ?")
            .bind(name, id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Update role error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

bool deleteRole(mysqlx::Session& session, int id) {
    try {
        session.startTransaction();
        session.sql("DELETE FROM role WHERE id = ?")
            .bind(id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Delete role error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}
