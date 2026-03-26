#pragma once

#include "DbConnection.h"
#include "SqlFileLoader.h"

#include <pqxx/pqxx>
#include <string>
#include <vector>

class DatabaseGateway {
public:
    DatabaseGateway(DbConnection& dbConnection, SqlFileLoader& sqlFileLoader);

    pqxx::result executeQuery(
        const std::string& queryFileName,
        const std::vector<std::string>& params = {});

    void executeCommand(
        const std::string& queryFileName,
        const std::vector<std::string>& params = {});

private:
    pqxx::result executeParams(
        pqxx::work& tx,
        const std::string& sql,
        const std::vector<std::string>& params);

    DbConnection& m_dbConnection;
    SqlFileLoader& m_sqlFileLoader;
};
