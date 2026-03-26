SELECT
    username,
    role_name,
    is_active
FROM registry.verify_user_credentials(
    $1::varchar,
    $2::varchar
);
