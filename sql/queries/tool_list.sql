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
FROM registry.get_tools(
    NULLIF($1::varchar, ''),
    NULLIF($2::varchar, ''),
    NULLIF($3::varchar, '')
);
