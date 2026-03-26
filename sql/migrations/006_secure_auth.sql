CREATE EXTENSION IF NOT EXISTS pgcrypto;

DROP FUNCTION IF EXISTS registry.hash_password(VARCHAR);
DROP FUNCTION IF EXISTS registry.verify_user_credentials(VARCHAR, VARCHAR);
DROP FUNCTION IF EXISTS registry.create_user(VARCHAR, VARCHAR, VARCHAR);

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
      AND u.password_hash = crypt(p_password, u.password_hash);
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
        crypt(p_password, gen_salt('bf')),
        p_role_name,
        TRUE
    );
END;
$$;

CREATE OR REPLACE FUNCTION registry.change_user_password(
    p_username VARCHAR,
    p_new_password VARCHAR
)
RETURNS VOID
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE registry.app_users
    SET password_hash = crypt(p_new_password, gen_salt('bf'))
    WHERE username = p_username;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Пользователь % не найден', p_username;
    END IF;
END;
$$;
