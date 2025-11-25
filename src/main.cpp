
#include <iostream>
#include <memory>
#include <mysqlx/xdevapi.h>
#include "migration.h"
#include "user.h"
#include "role.h"
#include "member.h"
#include "trainer.h"

class MySQLConnection {
private:
    std::unique_ptr<mysqlx::Session> session;
    std::string connection_uri;

public:
    // Constructor with connection parameters
    MySQLConnection(const std::string& host, 
                   int port,
                   const std::string& user, 
                   const std::string& password,
                   const std::string& schema = "")
        : connection_uri(buildConnectionURI(host, port, user, password, schema)) {}

    // Constructor with direct URI
    explicit MySQLConnection(const std::string& uri) 
        : connection_uri(uri) {}

    // Connect to MySQL server
    bool connect() {
        try {
            session = std::make_unique<mysqlx::Session>(connection_uri);
            std::cout << "Connected to MySQL server successfully\n";
            return true;
        } catch (const mysqlx::Error& err) {
            std::cerr << "Connection error: " << err.what() << std::endl;
            return false;
        }
    }

    // Disconnect from server
    void disconnect() {
        if (session) {
            session->close();
            session.reset();
            std::cout << "Disconnected from MySQL server\n";
        }
    }

    // Check if connected
    bool isConnected() const {
        return session != nullptr;
    }

    // Get session for operations
    mysqlx::Session* getSession() {
        return session.get();
    }

    // Execute SQL query
    mysqlx::SqlResult executeSQL(const std::string& query) {
        if (!session) {
            throw std::runtime_error("Not connected to database");
        }
        return session->sql(query).execute();
    }

    // Get schema
    mysqlx::Schema getSchema(const std::string& schema_name) {
        if (!session) {
            throw std::runtime_error("Not connected to database");
        }
        return session->getSchema(schema_name);
    }

    ~MySQLConnection() {
        disconnect();
    }

private:
    std::string buildConnectionURI(const std::string& host, 
                                   int port,
                                   const std::string& user, 
                                   const std::string& password,
                                   const std::string& schema) {
        std::string uri = "mysqlx://" + user + ":" + password + "@" + host;
        
        if (port > 0) {
            uri += ":" + std::to_string(port);
        }
        
        if (!schema.empty()) {
            uri += "/" + schema;
        }
        
        return uri;
    }
};

// Example usage
int main() {
    try {
        // Use your actual DB name here
        MySQLConnection conn("127.0.0.1", 33060, "root", "root", "looksmax");

        if (conn.connect()) {
            // Run migrations on startup
            runMigrations(*conn.getSession());


            // Seed roles if not exist (by name)
            {
                auto result = conn.getSession()->sql("SELECT id FROM role WHERE name = ?").bind("admin").execute();
                if (!result.fetchOne()) {
                    createRole(*conn.getSession(), "admin");
                }
            }
            {
                auto result = conn.getSession()->sql("SELECT id FROM role WHERE name = ?").bind("member").execute();
                if (!result.fetchOne()) {
                    createRole(*conn.getSession(), "member");
                }
            }

            // Seed users if not exist (by username)
            {
                auto result = conn.getSession()->sql("SELECT id FROM user WHERE username = ?").bind("admin").execute();
                if (!result.fetchOne()) {
                    createUser(*conn.getSession(), "admin", "admin123", 1); // role_id 1 assumed for admin
                }
            }
            {
                auto result = conn.getSession()->sql("SELECT id FROM user WHERE username = ?").bind("member1").execute();
                if (!result.fetchOne()) {
                    createUser(*conn.getSession(), "member1", "memberpass", 2); // role_id 2 assumed for member
                }
            }

            // Seed member if not exist (by user_id)
            {
                auto result = conn.getSession()->sql("SELECT id FROM member WHERE user_id = ?").bind(2).execute();
                if (!result.fetchOne()) {
                    createMember(*conn.getSession(), 2, "2025-11-22");
                }
            }

            // Seed trainer if not exist (by name)
            {
                auto result = conn.getSession()->sql("SELECT id FROM trainer WHERE name = ?").bind("John Doe").execute();
                if (!result.fetchOne()) {
                    createTrainer(*conn.getSession(), "John Doe", "Strength");
                }
            }

            std::cout << "Migrations and sample data inserted.\n";
            std::cin.get();
        }
    } catch (const mysqlx::Error& err) {
        std::cerr << "MySQL Error: " << err.what() << std::endl;
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Standard exception: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}