# Travel Tracker — Model B CLI Contract

All input is stdin line protocol. Blank lines are ignored. Every response is stdout.
Successful mutations print `OK ...`; every invalid line prints `ERR <CODE>` and the
process still exits 0. `EXIT`, `QUIT`, or EOF terminate with status 0.

## Commands
- `ADD id=<id> dest=<place> year=<1900..2100> days=<1..365> cost=<0..100000000> rating=<0..10000> activity=<beach|city|nature|food|culture> [photos=<0..999>]`
  Adds a trip. Duplicate id -> `ERR EXISTS`.
- `UPDATE id=<id> <field>=<value> ...` changes one or more of dest/year/days/cost/
  rating/activity/photos. Unknown id -> `ERR NOT_FOUND`.
- `REMOVE id=<id>` removes a trip and journals the deletion.
- `ROLLBACK [steps=<1..500>]` reverses the most recent successful mutations,
  newest first. Default 1. More steps than history -> `ERR EMPTY`.
- `FILTER [activity=] [status=past|future] [year=] [min_rating=] [max_rating=]
  [min_days=] [max_days=] [max_cost=] [sort=id|dest|year|days|cost|rating|photos|activity]
  [order=asc|desc] [top=<1..100>]`; `past` means year < 2026, `future` means
  year >= 2026. The primary sort is followed by id ascending as a stable tie-break.
- `LEADERBOARD [key=rating|cost|days|photos] [top=<1..100>]` ranks descending with
  id ascending as the tie-break; key defaults to rating, top to 10.
- `REPORT [scope=all|past|future]` emits count, total_days, total_cost, floor
  average rating, lower median rating, nearest-rank p90 rating, and count of
  ratings >= 9000 ("outliers").

## Canonical output
- `OK ADD id=<id>`
- `OK UPDATE id=<id> changed=<count>`
- `OK REMOVE id=<id>`
- `OK ROLLBACK steps=<n>`
- `FILTER count=<n>` then zero or more
  `ROW id=<id> dest=<dest> year=<y> status=<past|future> days=<d> cost=<c> rating=<r> activity=<a> photos=<p>`
- `LEADERBOARD key=<key> count=<n>` then `RANK rank=<i> id=<id> <key>=<value>`
- `REPORT scope=<scope> count=<n> total_days=<n> total_cost=<n> avg_rating=<n> median_rating=<n> p90_rating=<n> outliers=<n>`
- `BYE` on EXIT/QUIT.

## Error codes
`ERR BAD_CMD`, `ERR SYNTAX`, `ERR DUP_FIELD`, `ERR MISSING_ARG`, `ERR BAD_ARG`,
`ERR BAD_INT`, `ERR RANGE`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`.
