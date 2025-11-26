#pragma once
#include <string>
#include <mysqlx/xdevapi.h>

struct Member {
    int member_ID;
    int category_ID;
    std::string name;
    std::string gender;
    std::string contact_no;
    std::string address;
    std::string join_date;

    // CRUD operations
    static bool exists(mysqlx::Session& session, const std::string& name);
    static void create(mysqlx::Session& session, int category_ID, const std::string& name, const std::string& gender, const std::string& contact_no, const std::string& address, const std::string& join_date);
    static Member getByName(mysqlx::Session& session, const std::string& name);
    static void updateContact(mysqlx::Session& session, int member_ID, const std::string& contact_no);
    static void remove(mysqlx::Session& session, int member_ID);
};
