#include "subscription.h"
#include <iostream>

bool Subscription::exists(mysqlx::Session& session, int member_ID, const std::string& start_date) {
    auto res = session.sql("SELECT subscription_ID FROM subscription WHERE member_ID = ? AND start_date = ?")
        .bind(member_ID).bind(start_date).execute();
    return res.count() > 0;
}

void Subscription::create(mysqlx::Session& session, const std::string& start_date, const std::string& end_date, const std::string& payment_status, double amount_paid, int member_ID) {
    session.sql("INSERT INTO subscription (start_date, end_date, payment_status, amount_paid, member_ID) VALUES (?, ?, ?, ?, ?)")
        .bind(start_date).bind(end_date).bind(payment_status).bind(amount_paid).bind(member_ID).execute();
}

Subscription Subscription::getByMemberAndStart(mysqlx::Session& session, int member_ID, const std::string& start_date) {
    auto res = session.sql("SELECT subscription_ID, start_date, end_date, payment_status, amount_paid, member_ID FROM subscription WHERE member_ID = ? AND start_date = ?")
        .bind(member_ID).bind(start_date).execute();
    if (res.count() == 0) throw std::runtime_error("Subscription not found");
    auto row = res.fetchOne();
    return Subscription{row.get(0).get<int>(), row.get(1).get<std::string>(), row.get(2).get<std::string>(), row.get(3).get<std::string>(), row.get(4).get<double>(), row.get(5).get<int>()};
}

void Subscription::updatePaymentStatus(mysqlx::Session& session, int subscription_ID, const std::string& payment_status) {
    session.sql("UPDATE subscription SET payment_status = ? WHERE subscription_ID = ?")
        .bind(payment_status).bind(subscription_ID).execute();
}

void Subscription::remove(mysqlx::Session& session, int subscription_ID) {
    session.sql("DELETE FROM subscription WHERE subscription_ID = ?").bind(subscription_ID).execute();
}
