#pragma once
#include <string>
#include <optional>
#include <mysqlx/xdevapi.h>

struct Member {
    int id;
    int user_id;
    std::string join_date;
    std::optional<std::string> deleted_at;
};

// CRUD operations
bool createMember(mysqlx::Session& session, int user_id, const std::string& join_date);
std::optional<Member> getMemberById(mysqlx::Session& session, int id);
bool updateMember(mysqlx::Session& session, int id, int user_id, const std::string& join_date);
bool softDeleteMember(mysqlx::Session& session, int id);
