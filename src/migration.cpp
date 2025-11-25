#include "migration.h"
#include <iostream>
#include <vector>

// Helper to run a single SQL statement
static void runSQL(mysqlx::Session& session, const std::string& sql) {
    try {
        session.sql(sql).execute();
    } catch (const mysqlx::Error& err) {
        std::cerr << "Migration error: " << err.what() << std::endl;
    }
}

void runMigrations(mysqlx::Session& session) {
    // Create roles table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS role (
            id INT AUTO_INCREMENT PRIMARY KEY,
            name VARCHAR(32) NOT NULL UNIQUE
        )
    )SQL");

    // Create users table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS user (
            id INT AUTO_INCREMENT PRIMARY KEY,
            username VARCHAR(64) NOT NULL UNIQUE,
            password_hash VARCHAR(64) NOT NULL,
            role_id INT NOT NULL,
            deleted_at DATETIME NULL,
            FOREIGN KEY (role_id) REFERENCES role(id)
        )
    )SQL");

    // Add more tables as needed (e.g., member, trainer, subscription, attendance, payment)
    // Example: member table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS member (
            id INT AUTO_INCREMENT PRIMARY KEY,
            user_id INT NOT NULL,
            join_date DATE NOT NULL,
            deleted_at DATETIME NULL,
            FOREIGN KEY (user_id) REFERENCES user(id)
        )
    )SQL");

    // Trainer table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS trainer (
            id INT AUTO_INCREMENT PRIMARY KEY,
            name VARCHAR(64) NOT NULL,
            specialty VARCHAR(64) NOT NULL,
            deleted_at DATETIME NULL
        )
    )SQL");
}
