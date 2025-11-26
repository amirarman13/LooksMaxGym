#pragma once
#include <string>
#include <mysqlx/xdevapi.h>

struct Report {
    int report_ID;
    std::string report_date;
    double total_income;
    int expired_members;
    int expiring_members;

    // Search by date
    static Report getByDate(mysqlx::Session& session, const std::string& date);
};
