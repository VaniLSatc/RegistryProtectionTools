SELECT
    registry_code,
    name,
    category,
    developer,
    version,
    certificate_number,
    certificate_expiry_date,
    supported_os,
    license_type,
    description
FROM registry.get_tool_by_registry_code($1::varchar);
