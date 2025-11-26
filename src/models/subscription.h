#pragma once
#include <string>
#include <mysqlx/xdevapi.h>

struct Subscription {
    int subscription_ID;
    std::string start_date;
    std::string end_date;
    std::string payment_status;
    double amount_paid;
    int member_ID;

    // CRUD operations
    static bool exists(mysqlx::Session& session, int member_ID, const std::string& start_date);
    static void create(mysqlx::Session& session, const std::string& start_date, const std::string& end_date, const std::string& payment_status, double amount_paid, int member_ID);
    static Subscription getByMemberAndStart(mysqlx::Session& session, int member_ID, const std::string& start_date);
    static void updatePaymentStatus(mysqlx::Session& session, int subscription_ID, const std::string& payment_status);
    static void remove(mysqlx::Session& session, int subscription_ID);
};
