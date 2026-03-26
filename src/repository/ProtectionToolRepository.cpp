#include "ProtectionToolRepository.h"

ProtectionToolRepository::ProtectionToolRepository(DatabaseGateway& databaseGateway)
    : m_databaseGateway(databaseGateway) {}

std::vector<ProtectionTool> ProtectionToolRepository::findAll(const ProtectionToolFilter& filter) {
    const auto result = m_databaseGateway.executeQuery(
        "tool_list.sql",
        {
            filter.searchText,
            filter.category,
            filter.developer
        }
    );

    std::vector<ProtectionTool> items;
    items.reserve(result.size());

    for (const auto& row : result) {
        items.push_back(mapRow(row));
    }

    return items;
}

std::optional<ProtectionTool> ProtectionToolRepository::findByRegistryCode(const std::string& registryCode) {
    const auto result = m_databaseGateway.executeQuery(
        "tool_get_by_registry_code.sql",
        { registryCode }
    );

    if (result.empty()) {
        return std::nullopt;
    }

    return mapRow(result[0]);
}

void ProtectionToolRepository::create(const ProtectionTool& tool) {
    m_databaseGateway.executeCommand(
        "tool_create.sql",
        {
            tool.registryCode,
            tool.name,
            tool.category,
            tool.developer,
            tool.version,
            tool.certificateNumber.value_or(""),
            tool.certificateExpiryDate.value_or(""),
            tool.supportedOs.value_or(""),
            tool.licenseType.value_or(""),
            tool.description.value_or("")
        }
    );
}

void ProtectionToolRepository::update(const ProtectionTool& tool) {
    m_databaseGateway.executeCommand(
        "tool_update.sql",
        {
            tool.registryCode,
            tool.name,
            tool.category,
            tool.developer,
            tool.version,
            tool.certificateNumber.value_or(""),
            tool.certificateExpiryDate.value_or(""),
            tool.supportedOs.value_or(""),
            tool.licenseType.value_or(""),
            tool.description.value_or("")
        }
    );
}

void ProtectionToolRepository::removeByRegistryCode(const std::string& registryCode) {
    m_databaseGateway.executeCommand(
        "tool_delete.sql",
        { registryCode }
    );
}

ProtectionTool ProtectionToolRepository::mapRow(const pqxx::row& row) {
    ProtectionTool tool;

    tool.registryCode = row["registry_code"].as<std::string>();
    tool.name = row["name"].as<std::string>();
    tool.category = row["category"].as<std::string>();
    tool.developer = row["developer"].as<std::string>();
    tool.version = row["version"].as<std::string>();

    if (!row["certificate_number"].is_null()) {
        tool.certificateNumber = row["certificate_number"].as<std::string>();
    }

    if (!row["certificate_expiry_date"].is_null()) {
        tool.certificateExpiryDate = row["certificate_expiry_date"].c_str();
    }

    if (!row["supported_os"].is_null()) {
        tool.supportedOs = row["supported_os"].as<std::string>();
    }

    if (!row["license_type"].is_null()) {
        tool.licenseType = row["license_type"].as<std::string>();
    }

    if (!row["description"].is_null()) {
        tool.description = row["description"].as<std::string>();
    }

    return tool;
}
