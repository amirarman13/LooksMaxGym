#include "trainer.h"
#include <iostream>

bool createTrainer(mysqlx::Session& session, const std::string& name, const std::string& specialty) {
    try {
        session.startTransaction();
        session.sql("INSERT INTO trainer (name, specialty) VALUES (?, ?)")
            .bind(name, specialty).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Create trainer error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

std::optional<Trainer> getTrainerById(mysqlx::Session& session, int id) {
    try {
        auto result = session.sql("SELECT id, name, specialty, deleted_at FROM trainer WHERE id = ?")
            .bind(id).execute();
        auto row = result.fetchOne();
        if (!row) return std::nullopt;
        Trainer trainer {
            row[0].get<int>(),
            row[1].get<std::string>(),
            row[2].get<std::string>(),
            row[3].isNull() ? std::nullopt : std::make_optional(row[3].get<std::string>())
        };
        return trainer;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Get trainer error: " << err.what() << std::endl;
        return std::nullopt;
    }
}

bool updateTrainer(mysqlx::Session& session, int id, const std::string& name, const std::string& specialty) {
    try {
        session.startTransaction();
        session.sql("UPDATE trainer SET name = ?, specialty = ? WHERE id = ?")
            .bind(name, specialty, id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Update trainer error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}

bool softDeleteTrainer(mysqlx::Session& session, int id) {
    try {
        session.startTransaction();
        session.sql("UPDATE trainer SET deleted_at = NOW() WHERE id = ?")
            .bind(id).execute();
        session.commit();
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Soft delete trainer error: " << err.what() << std::endl;
        session.rollback();
        return false;
    }
}
