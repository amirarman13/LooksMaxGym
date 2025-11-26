#include "MySQLConnection.h"

MySQLConnection::MySQLConnection(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& schema)
    : connection_uri(buildConnectionURI(host, port, user, password, schema)) {}

MySQLConnection::~MySQLConnection() {
    disconnect();
}

bool MySQLConnection::connect() {
    try {
        session = std::make_unique<mysqlx::Session>(connection_uri);
        std::cout << "Connected to MySQL server successfully\n";
        return true;
    } catch (const mysqlx::Error& err) {
        std::cerr << "Connection error: " << err.what() << std::endl;
        return false;
    }
}

void MySQLConnection::disconnect() {
    if (session) {
        session->close();
        session.reset();
        std::cout << "Disconnected from MySQL server\n";
    }
}

bool MySQLConnection::isConnected() const {
    return session != nullptr;
}

mysqlx::Session* MySQLConnection::getSession() {
    return session.get();
}

std::string MySQLConnection::buildConnectionURI(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& schema) {
    std::string uri = "mysqlx://" + user + ":" + password + "@" + host;
    if (port > 0) {
        uri += ":" + std::to_string(port);
    }
    if (!schema.empty()) {
        uri += "/" + schema;
    }
    return uri;
}
