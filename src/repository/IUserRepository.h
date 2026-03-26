#pragma once

#include "domain/UserAccount.h"
#include <optional>
#include <string>
#include <vector>

class IUserRepository {
public:
    virtual ~IUserRepository() = default;

    virtual std::optional<UserAccount> authenticate(
        const std::string& username,
        const std::string& password) = 0;

    virtual std::vector<UserAccount> findAll() = 0;

    virtual void create(
        const std::string& username,
        const std::string& password,
        UserRole role) = 0;

    virtual void updateRole(
        const std::string& username,
        UserRole role) = 0;

    virtual void setActive(
        const std::string& username,
        bool isActive) = 0;

    virtual void changePassword(
        const std::string& username,
        const std::string& newPassword) = 0;
};
