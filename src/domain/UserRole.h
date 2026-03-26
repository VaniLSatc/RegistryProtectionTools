#pragma once

#include <QString>
#include <string>

enum class UserRole {
    Admin,
    Editor,
    Observer
};

inline std::string toString(UserRole role) {
    switch (role) {
        case UserRole::Admin: return "ADMIN";
        case UserRole::Editor: return "EDITOR";
        case UserRole::Observer: return "OBSERVER";
        default: return "OBSERVER";
    }
}

inline QString toDisplayString(UserRole role) {
    switch (role) {
        case UserRole::Admin: return "Администратор";
        case UserRole::Editor: return "Редактор";
        case UserRole::Observer: return "Наблюдатель";
        default: return "Наблюдатель";
    }
}

inline UserRole userRoleFromString(const std::string& value) {
    if (value == "ADMIN") {
        return UserRole::Admin;
    }
    if (value == "EDITOR") {
        return UserRole::Editor;
    }
    return UserRole::Observer;
}
