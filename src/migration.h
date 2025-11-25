#pragma once
#include <mysqlx/xdevapi.h>
#include <string>

// Runs migration SQL to create tables if not exist
void runMigrations(mysqlx::Session& session);
