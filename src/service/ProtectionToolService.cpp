#include "ProtectionToolService.h"

#include "domain/ValidationError.h"

#include <regex>

ProtectionToolService::ProtectionToolService(IProtectionToolRepository& repository)
    : m_repository(repository) {}

std::vector<ProtectionTool> ProtectionToolService::getAll(const ProtectionToolFilter& filter) const {
    return m_repository.findAll(filter);
}

std::optional<ProtectionTool> ProtectionToolService::getByRegistryCode(const std::string& registryCode) const {
    return m_repository.findByRegistryCode(registryCode);
}

void ProtectionToolService::add(const ProtectionTool& tool) const {
    validate(tool);

    if (m_repository.findByRegistryCode(tool.registryCode).has_value()) {
        throw ValidationError("Запись с таким кодом реестра уже существует");
    }

    m_repository.create(tool);
}

void ProtectionToolService::edit(const ProtectionTool& tool) const {
    validate(tool);

    if (!m_repository.findByRegistryCode(tool.registryCode).has_value()) {
        throw ValidationError("Редактируемая запись не найдена");
    }

    m_repository.update(tool);
}

void ProtectionToolService::deleteByRegistryCode(const std::string& registryCode) const {
    if (registryCode.empty()) {
        throw ValidationError("Не выбран код реестра для удаления");
    }

    m_repository.removeByRegistryCode(registryCode);
}

void ProtectionToolService::validate(const ProtectionTool& tool) const {
    if (tool.registryCode.empty()) {
        throw ValidationError("Поле 'Код реестра' обязательно");
    }

    if (tool.name.empty()) {
        throw ValidationError("Поле 'Наименование' обязательно");
    }

    if (tool.category.empty()) {
        throw ValidationError("Поле 'Категория' обязательно");
    }

    if (tool.developer.empty()) {
        throw ValidationError("Поле 'Разработчик' обязательно");
    }

    if (tool.version.empty()) {
        throw ValidationError("Поле 'Версия' обязательно");
    }

    const std::regex registryCodePattern("^[A-Z0-9\\-]{3,32}$");
    if (!std::regex_match(tool.registryCode, registryCodePattern)) {
        throw ValidationError("Код реестра должен содержать только A-Z, 0-9 и дефис");
    }

    if (tool.certificateExpiryDate.has_value()) {
        const std::regex datePattern("^\\d{4}-\\d{2}-\\d{2}$");
        if (!tool.certificateExpiryDate->empty() &&
            !std::regex_match(*tool.certificateExpiryDate, datePattern)) {
            throw ValidationError("Дата сертификата должна быть в формате YYYY-MM-DD");
        }
    }
}
