CREATE OR REPLACE FUNCTION registry.get_tools(
    p_search_text VARCHAR DEFAULT NULL,
    p_category VARCHAR DEFAULT NULL,
    p_developer VARCHAR DEFAULT NULL
)
RETURNS TABLE (
    registry_code VARCHAR,
    name VARCHAR,
    category VARCHAR,
    developer VARCHAR,
    version VARCHAR,
    certificate_number VARCHAR,
    certificate_expiry_date DATE,
    supported_os VARCHAR,
    license_type VARCHAR,
    description TEXT
)
LANGUAGE sql
AS $$
    SELECT
        t.registry_code,
        t.name,
        t.category,
        t.developer,
        t.version,
        t.certificate_number,
        t.certificate_expiry_date,
        t.supported_os,
        t.license_type,
        t.description
    FROM registry.protection_tools t
    WHERE
        (
            p_search_text IS NULL
            OR btrim(p_search_text) = ''
            OR t.registry_code ILIKE '%' || p_search_text || '%'
            OR t.name ILIKE '%' || p_search_text || '%'
            OR t.certificate_number ILIKE '%' || p_search_text || '%'
        )
        AND (
            p_category IS NULL
            OR btrim(p_category) = ''
            OR t.category ILIKE '%' || p_category || '%'
        )
        AND (
            p_developer IS NULL
            OR btrim(p_developer) = ''
            OR t.developer ILIKE '%' || p_developer || '%'
        )
    ORDER BY t.name;
$$;

CREATE OR REPLACE FUNCTION registry.get_tool_by_registry_code(
    p_registry_code VARCHAR
)
RETURNS TABLE (
    registry_code VARCHAR,
    name VARCHAR,
    category VARCHAR,
    developer VARCHAR,
    version VARCHAR,
    certificate_number VARCHAR,
    certificate_expiry_date DATE,
    supported_os VARCHAR,
    license_type VARCHAR,
    description TEXT
)
LANGUAGE sql
AS $$
    SELECT
        t.registry_code,
        t.name,
        t.category,
        t.developer,
        t.version,
        t.certificate_number,
        t.certificate_expiry_date,
        t.supported_os,
        t.license_type,
        t.description
    FROM registry.protection_tools t
    WHERE t.registry_code = p_registry_code;
$$;

CREATE OR REPLACE FUNCTION registry.create_tool(
    p_registry_code VARCHAR,
    p_name VARCHAR,
    p_category VARCHAR,
    p_developer VARCHAR,
    p_version VARCHAR,
    p_certificate_number VARCHAR,
    p_certificate_expiry_date DATE,
    p_supported_os VARCHAR,
    p_license_type VARCHAR,
    p_description TEXT
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    INSERT INTO registry.protection_tools (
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
    )
    VALUES (
        p_registry_code,
        p_name,
        p_category,
        p_developer,
        p_version,
        NULLIF(p_certificate_number, ''),
        p_certificate_expiry_date,
        NULLIF(p_supported_os, ''),
        NULLIF(p_license_type, ''),
        NULLIF(p_description, '')
    );
END;
$$;

CREATE OR REPLACE FUNCTION registry.update_tool(
    p_registry_code VARCHAR,
    p_name VARCHAR,
    p_category VARCHAR,
    p_developer VARCHAR,
    p_version VARCHAR,
    p_certificate_number VARCHAR,
    p_certificate_expiry_date DATE,
    p_supported_os VARCHAR,
    p_license_type VARCHAR,
    p_description TEXT
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE registry.protection_tools
    SET
        name = p_name,
        category = p_category,
        developer = p_developer,
        version = p_version,
        certificate_number = NULLIF(p_certificate_number, ''),
        certificate_expiry_date = p_certificate_expiry_date,
        supported_os = NULLIF(p_supported_os, ''),
        license_type = NULLIF(p_license_type, ''),
        description = NULLIF(p_description, '')
    WHERE registry_code = p_registry_code;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Запись с registry_code=% не найдена', p_registry_code;
    END IF;
END;
$$;

CREATE OR REPLACE FUNCTION registry.delete_tool(
    p_registry_code VARCHAR
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    DELETE FROM registry.protection_tools
    WHERE registry_code = p_registry_code;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Запись с registry_code=% не найдена', p_registry_code;
    END IF;
END;
$$;
