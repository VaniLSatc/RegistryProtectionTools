CREATE OR REPLACE VIEW registry.v_protection_tools AS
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
    description,
    created_at,
    updated_at
FROM registry.protection_tools;
