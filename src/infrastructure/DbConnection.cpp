#include "DbConnection.h"

#include <sstream>
#include <stdexcept>

DbConnection::DbConnection(const DbSettings& settings) {
    std::ostringstream connectionString;
    connectionString
        << "host=" << settings.host.toStdString()
        << " port=" << settings.port
        << " dbname=" << settings.dbname.toStdString()
        << " user=" << settings.user.toStdString()
        << " password=" << settings.password.toStdString();

    m_connection = std::make_unique<pqxx::connection>(connectionString.str());

    if (!m_connection->is_open()) {
        throw std::runtime_error("Не удалось подключиться к PostgreSQL");
    }
}

pqxx::connection& DbConnection::connection() {
    return *m_connection;
}
