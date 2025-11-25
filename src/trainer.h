#pragma once
#include <string>
#include <optional>
#include <mysqlx/xdevapi.h>

struct Trainer {
    int id;
    std::string name;
    std::string specialty;
    std::optional<std::string> deleted_at;
};

// CRUD operations
bool createTrainer(mysqlx::Session& session, const std::string& name, const std::string& specialty);
std::optional<Trainer> getTrainerById(mysqlx::Session& session, int id);
bool updateTrainer(mysqlx::Session& session, int id, const std::string& name, const std::string& specialty);
bool softDeleteTrainer(mysqlx::Session& session, int id);
