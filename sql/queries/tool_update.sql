SELECT registry.update_tool(
    $1::varchar,
    $2::varchar,
    $3::varchar,
    $4::varchar,
    $5::varchar,
    NULLIF($6::varchar, ''),
    NULLIF($7::varchar, '')::date,
    NULLIF($8::varchar, ''),
    NULLIF($9::varchar, ''),
    NULLIF($10::text, '')
);
