#pragma once

#include "domain/UserAccount.h"
#include "repository/IUserRepository.h"
#include <optional>
#include <string>

class AuthService {
public:
    explicit AuthService(IUserRepository& userRepository);

    std::optional<UserAccount> login(
        const std::string& username,
        const std::string& password) const;

private:
    IUserRepository& m_userRepository;
};
