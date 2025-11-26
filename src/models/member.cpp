#include "member.h"
#include <iostream>

bool Member::exists(mysqlx::Session& session, const std::string& name) {
    auto res = session.sql("SELECT member_ID FROM member WHERE name = ?").bind(name).execute();
    return res.count() > 0;
}

void Member::create(mysqlx::Session& session, int category_ID, const std::string& name, const std::string& gender, const std::string& contact_no, const std::string& address, const std::string& join_date) {
    session.sql("INSERT INTO member (category_ID, name, gender, contact_no, address, join_date) VALUES (?, ?, ?, ?, ?, ?)")
        .bind(category_ID).bind(name).bind(gender).bind(contact_no).bind(address).bind(join_date).execute();
}

Member Member::getByName(mysqlx::Session& session, const std::string& name) {
    auto res = session.sql("SELECT member_ID, category_ID, name, gender, contact_no, address, join_date FROM member WHERE name = ?").bind(name).execute();
    if (res.count() == 0) throw std::runtime_error("Member not found");
    auto row = res.fetchOne();
    return Member{row.get(0).get<int>(), row.get(1).get<int>(), row.get(2).get<std::string>(), row.get(3).get<std::string>(), row.get(4).get<std::string>(), row.get(5).get<std::string>(), row.get(6).get<std::string>()};
}

void Member::updateContact(mysqlx::Session& session, int member_ID, const std::string& contact_no) {
    session.sql("UPDATE member SET contact_no = ? WHERE member_ID = ?")
        .bind(contact_no).bind(member_ID).execute();
}

void Member::remove(mysqlx::Session& session, int member_ID) {
    session.sql("DELETE FROM member WHERE member_ID = ?").bind(member_ID).execute();
}
