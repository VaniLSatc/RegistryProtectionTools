#include "AuthService.h"
#include "domain/ValidationError.h"

AuthService::AuthService(IUserRepository& userRepository)
    : m_userRepository(userRepository) {}

std::optional<UserAccount> AuthService::login(
    const std::string& username,
    const std::string& password) const {
    if (username.empty()) {
        throw ValidationError("Введите имя пользователя");
    }

    if (password.empty()) {
        throw ValidationError("Введите пароль");
    }

    auto user = m_userRepository.authenticate(username, password);
    if (!user.has_value()) {
        return std::nullopt;
    }

    if (!user->isActive) {
        throw ValidationError("Пользователь деактивирован");
    }

    return user;
}
