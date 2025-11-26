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
    // Admin table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS admin (
            admin_ID INT AUTO_INCREMENT PRIMARY KEY,
            username VARCHAR(64) NOT NULL UNIQUE,
            password VARCHAR(64) NOT NULL
        )
    )SQL");

    // Category table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS category (
            category_ID INT AUTO_INCREMENT PRIMARY KEY,
            category_name VARCHAR(64) NOT NULL UNIQUE,
            monthly_fee DECIMAL(10,2) NOT NULL
        )
    )SQL");

    // Member table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS member (
            member_ID INT AUTO_INCREMENT PRIMARY KEY,
            category_ID INT NOT NULL,
            name VARCHAR(64) NOT NULL,
            gender ENUM('Male', 'Female') NOT NULL,
            contact_no VARCHAR(32) NOT NULL,
            address VARCHAR(128) NOT NULL,
            join_date DATE NOT NULL,
            FOREIGN KEY (category_ID) REFERENCES category(category_ID)
        )
    )SQL");

    // Subscription table
    runSQL(session, R"SQL(
        CREATE TABLE IF NOT EXISTS subscription (
            subscription_ID INT AUTO_INCREMENT PRIMARY KEY,
            start_date DATE NOT NULL,
            end_date DATE NOT NULL,
            payment_status ENUM('Paid', 'Unpaid') NOT NULL,
            amount_paid DECIMAL(10,2) NOT NULL,
            member_ID INT NOT NULL,
            FOREIGN KEY (member_ID) REFERENCES member(member_ID)
        )
    )SQL");

    // Report view (as a view, not a table)
    runSQL(session, R"SQL(
        CREATE OR REPLACE VIEW report AS
        SELECT 
            CURRENT_DATE() AS report_date,
            SUM(s.amount_paid) AS total_income,
            SUM(CASE WHEN s.end_date < CURRENT_DATE() THEN 1 ELSE 0 END) AS expired_members,
            SUM(CASE WHEN s.end_date BETWEEN CURRENT_DATE() AND DATE_ADD(CURRENT_DATE(), INTERVAL 7 DAY) THEN 1 ELSE 0 END) AS expiring_members
        FROM subscription s
    )SQL");
}
