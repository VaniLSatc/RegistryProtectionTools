#pragma once

#include <optional>
#include <string>

struct ProtectionTool {
    std::string registryCode;
    std::string name;
    std::string category;
    std::string developer;
    std::string version;
    std::optional<std::string> certificateNumber;
    std::optional<std::string> certificateExpiryDate; // YYYY-MM-DD
    std::optional<std::string> supportedOs;
    std::optional<std::string> licenseType;
    std::optional<std::string> description;
};
