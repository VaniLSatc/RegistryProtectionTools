#pragma once

#include "repository/IProtectionToolRepository.h"

class ProtectionToolService {
public:
    explicit ProtectionToolService(IProtectionToolRepository& repository);

    std::vector<ProtectionTool> getAll(const ProtectionToolFilter& filter) const;
    std::optional<ProtectionTool> getByRegistryCode(const std::string& registryCode) const;
    void add(const ProtectionTool& tool) const;
    void edit(const ProtectionTool& tool) const;
    void deleteByRegistryCode(const std::string& registryCode) const;

private:
    void validate(const ProtectionTool& tool) const;

    IProtectionToolRepository& m_repository;
};
