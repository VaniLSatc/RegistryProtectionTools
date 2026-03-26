#pragma once

#include "Config.h"

#include <memory>
#include <pqxx/pqxx>

class DbConnection {
public:
    explicit DbConnection(const DbSettings& settings);

    pqxx::connection& connection();

private:
    std::unique_ptr<pqxx::connection> m_connection;
};
