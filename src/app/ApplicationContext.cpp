#include "ApplicationContext.h"

ApplicationContext::ApplicationContext(const QString& configPath)
    : m_config(configPath),
      m_dbConnection(m_config.dbSettings()),
      m_sqlFileLoader(m_config.sqlRoot()),
      m_databaseGateway(m_dbConnection, m_sqlFileLoader),
      m_protectionToolRepository(m_databaseGateway),
      m_userRepository(m_databaseGateway),
      m_protectionToolService(m_protectionToolRepository),
      m_authService(m_userRepository),
      m_userAdminService(m_userRepository) {}

ProtectionToolService& ApplicationContext::protectionToolService() {
    return m_protectionToolService;
}

AuthService& ApplicationContext::authService() {
    return m_authService;
}

UserAdminService& ApplicationContext::userAdminService() {
    return m_userAdminService;
}

QString ApplicationContext::appTitle() const {
    return m_config.appTitle();
}