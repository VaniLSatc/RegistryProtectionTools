CREATE SCHEMA IF NOT EXISTS registry;

CREATE TABLE IF NOT EXISTS registry.protection_tools (
    id BIGSERIAL PRIMARY KEY,
    registry_code VARCHAR(32) NOT NULL UNIQUE,
    name VARCHAR(255) NOT NULL,
    category VARCHAR(100) NOT NULL,
    developer VARCHAR(255) NOT NULL,
    version VARCHAR(50) NOT NULL,
    certificate_number VARCHAR(100),
    certificate_expiry_date DATE,
    supported_os VARCHAR(255),
    license_type VARCHAR(100),
    description TEXT,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT chk_registry_code_not_empty
        CHECK (length(btrim(registry_code)) > 0),

    CONSTRAINT chk_name_not_empty
        CHECK (length(btrim(name)) > 0),

    CONSTRAINT chk_category_not_empty
        CHECK (length(btrim(category)) > 0),

    CONSTRAINT chk_developer_not_empty
        CHECK (length(btrim(developer)) > 0),

    CONSTRAINT chk_version_not_empty
        CHECK (length(btrim(version)) > 0)
);

CREATE INDEX IF NOT EXISTS idx_protection_tools_registry_code
    ON registry.protection_tools (registry_code);

CREATE INDEX IF NOT EXISTS idx_protection_tools_name
    ON registry.protection_tools (name);

CREATE INDEX IF NOT EXISTS idx_protection_tools_category
    ON registry.protection_tools (category);

CREATE INDEX IF NOT EXISTS idx_protection_tools_developer
    ON registry.protection_tools (developer);

CREATE OR REPLACE FUNCTION registry.set_updated_at()
RETURNS TRIGGER
LANGUAGE plpgsql
AS $$
BEGIN
    NEW.updated_at := CURRENT_TIMESTAMP;
    RETURN NEW;
END;
$$;

DROP TRIGGER IF EXISTS trg_protection_tools_updated_at ON registry.protection_tools;

CREATE TRIGGER trg_protection_tools_updated_at
BEFORE UPDATE ON registry.protection_tools
FOR EACH ROW
EXECUTE FUNCTION registry.set_updated_at();
