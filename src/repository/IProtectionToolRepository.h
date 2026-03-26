#pragma once

#include "domain/ProtectionTool.h"
#include "domain/ProtectionToolFilter.h"

#include <optional>
#include <string>
#include <vector>

class IProtectionToolRepository {
public:
    virtual ~IProtectionToolRepository() = default;

    virtual std::vector<ProtectionTool> findAll(const ProtectionToolFilter& filter) = 0;
    virtual std::optional<ProtectionTool> findByRegistryCode(const std::string& registryCode) = 0;
    virtual void create(const ProtectionTool& tool) = 0;
    virtual void update(const ProtectionTool& tool) = 0;
    virtual void removeByRegistryCode(const std::string& registryCode) = 0;
};
