# ShopSearch Model-B Protocol

Input is a line protocol on stdin; blank lines ignored. Commands are case-insensitive.
All money values are integer cents and all ratings are basis points (0..50000 = 0.00..5.00).

## Commands
- `REGISTER id name category price stock rating` creates one catalog product.
- `UPDATE id price stock rating` replaces mutable numeric fields.
- `REMOVE id` deletes one product.
- `SEARCH [category=C] [min_price=N] [max_price=N] [min_rating=N] [sort=price|rating|name|id] [limit=N]`
- `LEADERBOARD [category=C] [k=N]` ranks by rating descending, price ascending, name ascending, id ascending.
- `REPORT` prints integer catalog rollups.
- `ROLLBACK [steps=N]` undoes the last N successful mutations (default 1).
- `EXIT` / `QUIT` / EOF terminate with status 0.

Unknown commands, malformed tokens and invalid arity print `ERR SYNTAX`. Numeric bounds/type
failures print `ERR ARG`; duplicate ids `ERR EXISTS`; absent ids `ERR NOT_FOUND`;
empty rollback history `ERR EMPTY`. Every error leaves state unchanged and exit status 0.

IDs/names/categories are single ASCII alphanumeric/underscore/hyphen tokens (id <= 16,
name/category <= 24). Prices are 1..100000000, stock 0..10000000, rating 0..50000.
Search limits and rollback steps are 1..100.

## Outputs
Successful mutation: `OK <CMD> id=<id>`; rollback: `OK ROLLBACK undone=<n> remaining=<n>`.
Search: `COUNT <n>` then `ITEM id=... name=... category=... price=... stock=... rating=...`.
Leaderboard: `LEADERBOARD <n>` then `RANK=<r> id=... rating=... price=...`.
Report: `COUNT`, `IN_STOCK`, `OUT_OF_STOCK`, `AVG_PRICE`, `MEDIAN_PRICE`, `P90_PRICE`,
`AVG_RATING`, `TOTAL_VALUE`, all integer lines `KEY value` in that fixed order.
EOF, EXIT, QUIT always exit code 0.
