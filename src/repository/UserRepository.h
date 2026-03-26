#pragma once

#include "IUserRepository.h"
#include "infrastructure/DatabaseGateway.h"

class UserRepository : public IUserRepository {
public:
    explicit UserRepository(DatabaseGateway& databaseGateway);

    std::optional<UserAccount> authenticate(
        const std::string& username,
        const std::string& password) override;

    std::vector<UserAccount> findAll() override;

    void create(
        const std::string& username,
        const std::string& password,
        UserRole role) override;

    void updateRole(
        const std::string& username,
        UserRole role) override;

    void setActive(
        const std::string& username,
        bool isActive) override;

    void changePassword(
        const std::string& username,
        const std::string& newPassword) override;

private:
    static UserAccount mapRow(const pqxx::row& row);

    DatabaseGateway& m_databaseGateway;
};
