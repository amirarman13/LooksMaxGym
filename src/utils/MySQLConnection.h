#pragma once
#include <memory>
#include <string>
#include <mysqlx/xdevapi.h>
#include <iostream>

class MySQLConnection {
private:
    std::unique_ptr<mysqlx::Session> session;
    std::string connection_uri;

public:
    MySQLConnection(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& schema = "");
    ~MySQLConnection();

    bool connect();
    void disconnect();
    bool isConnected() const;
    mysqlx::Session* getSession();

private:
    std::string buildConnectionURI(const std::string& host, int port, const std::string& user, const std::string& password, const std::string& schema);
};
