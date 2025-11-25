#include "user.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

// Simple SHA-256 implementation using std::hash as a placeholder (not cryptographically secure)
static std::string hashPassword(const std::string& password) {
    std::hash<std::string> hasher;
    size_t hashed = hasher(password);
    std::stringstream ss;
    ss << std::hex << hashed;
    return ss.str();
}

bool createUser(mysqlx::Session& session, const std::string& username, const std::string& password_plain, int role_id) {
    std::string password_hash = hashPassword(password_plain);
    try {
        session.startTransaction();
        session.sql("INSERT INTO user (username, password_hash, role_id) VALUES (?, ?, ?)")
            .bind(username, password_hash, role_id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Create user error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

std::optional<User> getUserById(mysqlx::Session& session, int id) {
    try {
        auto result = session.sql("SELECT id, username, password_hash, role_id, deleted_at FROM user WHERE id = ?")
            .bind(id).execute();
        auto row = result.fetchOne();
        if (!row) return std::nullopt;
        User user {
            row[0].get<int>(),
            row[1].get<std::string>(),
            row[2].get<std::string>(),
            row[3].get<int>(),
            row[4].isNull() ? std::nullopt : std::make_optional(row[4].get<std::string>())
        };
        return user;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Get user error: " << err.what() << std::endl;
        return std::nullopt;
    }
}

bool updateUser(mysqlx::Session& session, int id, const std::string& username, int role_id) {
    try {
        session.startTransaction();
        session.sql("UPDATE user SET username = ?, role_id = ? WHERE id = ?")
            .bind(username, role_id, id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Update user error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

bool softDeleteUser(mysqlx::Session& session, int id) {
    try {
        session.startTransaction();
        // Set deleted_at to current timestamp
        session.sql("UPDATE user SET deleted_at = NOW() WHERE id = ?")
            .bind(id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Soft delete user error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}
