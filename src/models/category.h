#pragma once
#include <string>
#include <mysqlx/xdevapi.h>

struct Category {
    int category_ID;
    std::string category_name;
    double monthly_fee;

    // CRUD operations
    static bool exists(mysqlx::Session& session, const std::string& category_name);
    static void create(mysqlx::Session& session, const std::string& category_name, double monthly_fee);
    static Category getByName(mysqlx::Session& session, const std::string& category_name);
    static void updateFee(mysqlx::Session& session, int category_ID, double monthly_fee);
    static void remove(mysqlx::Session& session, int category_ID);
};
