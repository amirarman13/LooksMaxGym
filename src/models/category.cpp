#include "category.h"
#include <iostream>

bool Category::exists(mysqlx::Session& session, const std::string& category_name) {
    auto res = session.sql("SELECT category_ID FROM category WHERE category_name = ?").bind(category_name).execute();
    return res.count() > 0;
}

void Category::create(mysqlx::Session& session, const std::string& category_name, double monthly_fee) {
    session.sql("INSERT INTO category (category_name, monthly_fee) VALUES (?, ?)")
        .bind(category_name).bind(monthly_fee).execute();
}

Category Category::getByName(mysqlx::Session& session, const std::string& category_name) {
    auto res = session.sql("SELECT category_ID, category_name, monthly_fee FROM category WHERE category_name = ?").bind(category_name).execute();
    if (res.count() == 0) throw std::runtime_error("Category not found");
    auto row = res.fetchOne();
    return Category{row.get(0).get<int>(), row.get(1).get<std::string>(), row.get(2).get<double>()};
}

void Category::updateFee(mysqlx::Session& session, int category_ID, double monthly_fee) {
    session.sql("UPDATE category SET monthly_fee = ? WHERE category_ID = ?")
        .bind(monthly_fee).bind(category_ID).execute();
}

void Category::remove(mysqlx::Session& session, int category_ID) {
    session.sql("DELETE FROM category WHERE category_ID = ?").bind(category_ID).execute();
}
