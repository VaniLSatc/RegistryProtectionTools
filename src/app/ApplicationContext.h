#pragma once

#include "infrastructure/Config.h"
#include "infrastructure/DatabaseGateway.h"
#include "infrastructure/DbConnection.h"
#include "infrastructure/SqlFileLoader.h"
#include "repository/ProtectionToolRepository.h"
#include "repository/UserRepository.h"
#include "service/AuthService.h"
#include "service/ProtectionToolService.h"
#include "service/UserAdminService.h"

#include <QString>

class ApplicationContext {
public:
    explicit ApplicationContext(const QString& configPath);

    ProtectionToolService& protectionToolService();
    AuthService& authService();
    UserAdminService& userAdminService();
    QString appTitle() const;

private:
    Config m_config;
    DbConnection m_dbConnection;
    SqlFileLoader m_sqlFileLoader;
    DatabaseGateway m_databaseGateway;

    ProtectionToolRepository m_protectionToolRepository;
    UserRepository m_userRepository;

    ProtectionToolService m_protectionToolService;
    AuthService m_authService;
    UserAdminService m_userAdminService;
};
