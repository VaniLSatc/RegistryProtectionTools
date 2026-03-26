#pragma once

#include "IProtectionToolRepository.h"
#include "infrastructure/DatabaseGateway.h"

class ProtectionToolRepository : public IProtectionToolRepository {
public:
    explicit ProtectionToolRepository(DatabaseGateway& databaseGateway);

    std::vector<ProtectionTool> findAll(const ProtectionToolFilter& filter) override;
    std::optional<ProtectionTool> findByRegistryCode(const std::string& registryCode) override;
    void create(const ProtectionTool& tool) override;
    void update(const ProtectionTool& tool) override;
    void removeByRegistryCode(const std::string& registryCode) override;

private:
    static ProtectionTool mapRow(const pqxx::row& row);

    DatabaseGateway& m_databaseGateway;
};
