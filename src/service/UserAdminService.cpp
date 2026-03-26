#include "UserAdminService.h"
#include "domain/ValidationError.h"

UserAdminService::UserAdminService(IUserRepository& userRepository)
    : m_userRepository(userRepository) {}

std::vector<UserAccount> UserAdminService::getAllUsers() const {
    return m_userRepository.findAll();
}

void UserAdminService::changePassword(
    const std::string& username,
    const std::string& newPassword) const {
    if (username.empty()) {
        throw ValidationError("Имя пользователя обязательно");
    }

    if (newPassword.size() < 8) {
        throw ValidationError("Пароль должен содержать не менее 8 символов");
    }

    m_userRepository.changePassword(username, newPassword);
}

void UserAdminService::createUser(
    const std::string& username,
    const std::string& password,
    UserRole role) const {
    if (username.empty()) {
        throw ValidationError("Имя пользователя обязательно");
    }

    if (password.size() < 8) {
        throw ValidationError("Пароль должен содержать не менее 8 символов");
    }

    m_userRepository.create(username, password, role);
}

void UserAdminService::changeRole(
    const std::string& username,
    UserRole role) const {
    if (username.empty()) {
        throw ValidationError("Имя пользователя обязательно");
    }

    m_userRepository.updateRole(username, role);
}

void UserAdminService::setUserActive(
    const std::string& username,
    bool isActive) const {
    if (username.empty()) {
        throw ValidationError("Имя пользователя обязательно");
    }

    m_userRepository.setActive(username, isActive);
}
