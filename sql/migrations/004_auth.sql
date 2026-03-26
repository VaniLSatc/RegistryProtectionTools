CREATE TABLE IF NOT EXISTS registry.app_users (
    username VARCHAR(64) PRIMARY KEY,
    password_hash VARCHAR(255) NOT NULL,
    role_name VARCHAR(32) NOT NULL,
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT chk_app_users_username_not_empty
        CHECK (length(btrim(username)) > 0),

    CONSTRAINT chk_app_users_role_name
        CHECK (role_name IN ('ADMIN', 'EDITOR', 'OBSERVER'))
);

CREATE OR REPLACE FUNCTION registry.hash_password(p_password VARCHAR)
RETURNS VARCHAR
LANGUAGE sql
AS $$
    SELECT md5(p_password);
$$;

CREATE OR REPLACE FUNCTION registry.verify_user_credentials(
    p_username VARCHAR,
    p_password VARCHAR
)
RETURNS TABLE (
    username VARCHAR,
    role_name VARCHAR,
    is_active BOOLEAN
)
LANGUAGE sql
AS $$
    SELECT
        u.username,
        u.role_name,
        u.is_active
    FROM registry.app_users u
    WHERE u.username = p_username
      AND u.password_hash = registry.hash_password(p_password);
$$;

CREATE OR REPLACE FUNCTION registry.get_users()
RETURNS TABLE (
    username VARCHAR,
    role_name VARCHAR,
    is_active BOOLEAN,
    created_at TIMESTAMP
)
LANGUAGE sql
AS $$
    SELECT
        u.username,
        u.role_name,
        u.is_active,
        u.created_at
    FROM registry.app_users u
    ORDER BY u.username;
$$;

CREATE OR REPLACE FUNCTION registry.create_user(
    p_username VARCHAR,
    p_password VARCHAR,
    p_role_name VARCHAR
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    INSERT INTO registry.app_users (
        username,
        password_hash,
        role_name,
        is_active
    )
    VALUES (
        p_username,
        registry.hash_password(p_password),
        p_role_name,
        TRUE
    );
END;
$$;

CREATE OR REPLACE FUNCTION registry.update_user_role(
    p_username VARCHAR,
    p_role_name VARCHAR
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE registry.app_users
    SET role_name = p_role_name
    WHERE username = p_username;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Пользователь % не найден', p_username;
    END IF;
END;
$$;

CREATE OR REPLACE FUNCTION registry.set_user_active(
    p_username VARCHAR,
    p_is_active BOOLEAN
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE registry.app_users
    SET is_active = p_is_active
    WHERE username = p_username;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Пользователь % не найден', p_username;
    END IF;
END;
$$;

INSERT INTO registry.app_users (username, password_hash, role_name, is_active)
VALUES
    ('admin', registry.hash_password('admin123'), 'ADMIN', TRUE),
    ('editor', registry.hash_password('editor123'), 'EDITOR', TRUE),
    ('observer', registry.hash_password('observer123'), 'OBSERVER', TRUE)
ON CONFLICT (username) DO NOTHING;
