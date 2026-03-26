#pragma once

#include "UserRole.h"
#include <string>

struct UserAccount {
    std::string username;
    UserRole role{UserRole::Observer};
    bool isActive{true};
};
