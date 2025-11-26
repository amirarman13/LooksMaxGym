#include "admin.h"
#include <iostream>

bool Admin::exists(mysqlx::Session& session, const std::string& username) {
    auto res = session.sql("SELECT admin_ID FROM admin WHERE username = ?").bind(username).execute();
    return res.count() > 0;
}

void Admin::create(mysqlx::Session& session, const std::string& username, const std::string& password) {
    session.sql("INSERT INTO admin (username, password) VALUES (?, ?)")
        .bind(username).bind(password).execute();
}

Admin Admin::getByUsername(mysqlx::Session& session, const std::string& username) {
    auto res = session.sql("SELECT admin_ID, username, password FROM admin WHERE username = ?").bind(username).execute();
    if (res.count() == 0) throw std::runtime_error("Admin not found");
    auto row = res.fetchOne();
    return Admin{row.get(0).get<int>(), row.get(1).get<std::string>(), row.get(2).get<std::string>()};
}

void Admin::updatePassword(mysqlx::Session& session, int admin_ID, const std::string& newPassword) {
    session.sql("UPDATE admin SET password = ? WHERE admin_ID = ?")
        .bind(newPassword).bind(admin_ID).execute();
}

void Admin::remove(mysqlx::Session& session, int admin_ID) {
    session.sql("DELETE FROM admin WHERE admin_ID = ?").bind(admin_ID).execute();
}
