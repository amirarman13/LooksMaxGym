#include "member.h"
#include <iostream>

bool createMember(mysqlx::Session& session, int user_id, const std::string& join_date) {
    try {
        session.startTransaction();
        session.sql("INSERT INTO member (user_id, join_date) VALUES (?, ?)")
            .bind(user_id, join_date).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Create member error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

std::optional<Member> getMemberById(mysqlx::Session& session, int id) {
    try {
        auto result = session.sql("SELECT id, user_id, join_date, deleted_at FROM member WHERE id = ?")
            .bind(id).execute();
        auto row = result.fetchOne();
        if (!row) return std::nullopt;
        Member member {
            row[0].get<int>(),
            row[1].get<int>(),
            row[2].get<std::string>(),
            row[3].isNull() ? std::nullopt : std::make_optional(row[3].get<std::string>())
        };
        return member;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Get member error: " << err.what() << std::endl;
        return std::nullopt;
    }
}

bool updateMember(mysqlx::Session& session, int id, int user_id, const std::string& join_date) {
    try {
        session.startTransaction();
        session.sql("UPDATE member SET user_id = ?, join_date = ? WHERE id = ?")
            .bind(user_id, join_date, id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Update member error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

bool softDeleteMember(mysqlx::Session& session, int id) {
    try {
        session.startTransaction();
        session.sql("UPDATE member SET deleted_at = NOW() WHERE id = ?")
            .bind(id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Soft delete member error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}
