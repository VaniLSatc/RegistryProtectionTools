SELECT registry.set_user_active(
    $1::varchar,
    $2::boolean
);
