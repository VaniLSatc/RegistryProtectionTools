#include "DatabaseGateway.h"

#include <stdexcept>

DatabaseGateway::DatabaseGateway(DbConnection& dbConnection, SqlFileLoader& sqlFileLoader)
    : m_dbConnection(dbConnection),
      m_sqlFileLoader(sqlFileLoader) {}

pqxx::result DatabaseGateway::executeQuery(
    const std::string& queryFileName,
    const std::vector<std::string>& params) {
    pqxx::work tx(m_dbConnection.connection());
    const std::string sql = m_sqlFileLoader.load(QString::fromStdString(queryFileName));
    pqxx::result result = executeParams(tx, sql, params);
    tx.commit();
    return result;
}

void DatabaseGateway::executeCommand(
    const std::string& queryFileName,
    const std::vector<std::string>& params) {
    pqxx::work tx(m_dbConnection.connection());
    const std::string sql = m_sqlFileLoader.load(QString::fromStdString(queryFileName));
    executeParams(tx, sql, params);
    tx.commit();
}

pqxx::result DatabaseGateway::executeParams(
    pqxx::work& tx,
    const std::string& sql,
    const std::vector<std::string>& params) {
    switch (params.size()) {
        case 0:  return tx.exec_params(sql);
        case 1:  return tx.exec_params(sql, params[0]);
        case 2:  return tx.exec_params(sql, params[0], params[1]);
        case 3:  return tx.exec_params(sql, params[0], params[1], params[2]);
        case 4:  return tx.exec_params(sql, params[0], params[1], params[2], params[3]);
        case 5:  return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4]);
        case 6:  return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4], params[5]);
        case 7:  return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4], params[5], params[6]);
        case 8:  return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4], params[5], params[6], params[7]);
        case 9:  return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4], params[5], params[6], params[7], params[8]);
        case 10: return tx.exec_params(sql, params[0], params[1], params[2], params[3], params[4], params[5], params[6], params[7], params[8], params[9]);
        default:
            throw std::runtime_error("Слишком много параметров для SQL-запроса");
    }
}
