#pragma once

#include "domain/UserAccount.h"
#include "repository/IUserRepository.h"
#include <string>
#include <vector>

class UserAdminService {
public:
    explicit UserAdminService(IUserRepository& userRepository);

    std::vector<UserAccount> getAllUsers() const;

    void createUser(
        const std::string& username,
        const std::string& password,
        UserRole role) const;

    void changeRole(
        const std::string& username,
        UserRole role) const;

    void setUserActive(
        const std::string& username,
        bool isActive) const;

    void changePassword(
        const std::string& username,
        const std::string& newPassword) const;

private:
    IUserRepository& m_userRepository;
};
