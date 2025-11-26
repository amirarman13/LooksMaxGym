#include "report.h"
#include <iostream>

Report Report::getByDate(mysqlx::Session& session, const std::string& date) {
    auto res = session.sql("SELECT report_ID, report_date, total_income, expired_members, expiring_members FROM report WHERE report_date = ?")
        .bind(date).execute();
    if (res.count() == 0) throw std::runtime_error("Report not found");
    auto row = res.fetchOne();
    return Report{row.get(0).get<int>(), row.get(1).get<std::string>(), row.get(2).get<double>(), row.get(3).get<int>(), row.get(4).get<int>()};
}
