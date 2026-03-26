#include "UserRepository.h"

UserRepository::UserRepository(DatabaseGateway& databaseGateway)
    : m_databaseGateway(databaseGateway) {}

std::optional<UserAccount> UserRepository::authenticate(
    const std::string& username,
    const std::string& password) {
    const auto result = m_databaseGateway.executeQuery(
        "auth_login.sql",
        { username, password }
    );

    if (result.empty()) {
        return std::nullopt;
    }

    return mapRow(result[0]);
}

void UserRepository::changePassword(
    const std::string& username,
    const std::string& newPassword) {
    m_databaseGateway.executeCommand(
        "user_change_password.sql",
        { username, newPassword }
    );
}

std::vector<UserAccount> UserRepository::findAll() {
    const auto result = m_databaseGateway.executeQuery("user_list.sql");

    std::vector<UserAccount> users;
    users.reserve(result.size());

    for (const auto& row : result) {
        users.push_back(mapRow(row));
    }

    return users;
}

void UserRepository::create(
    const std::string& username,
    const std::string& password,
    UserRole role) {
    m_databaseGateway.executeCommand(
        "user_create.sql",
        { username, password, toString(role) }
    );
}

void UserRepository::updateRole(
    const std::string& username,
    UserRole role) {
    m_databaseGateway.executeCommand(
        "user_update_role.sql",
        { username, toString(role) }
    );
}

void UserRepository::setActive(
    const std::string& username,
    bool isActive) {
    m_databaseGateway.executeCommand(
        "user_set_active.sql",
        { username, isActive ? "true" : "false" }
    );
}

UserAccount UserRepository::mapRow(const pqxx::row& row) {
    UserAccount user;
    user.username = row["username"].as<std::string>();
    user.role = userRoleFromString(row["role_name"].as<std::string>());
    user.isActive = row["is_active"].as<bool>();
    return user;
}
