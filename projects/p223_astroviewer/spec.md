# AstroViewer — line-protocol sky catalog engine

Pure stdin -> stdout. One command per line, blank lines ignored, `QUIT` or EOF exits 0.
Every number is an integer. Angles are milli-degrees (mdeg), magnitudes are
milli-magnitudes (mmag). Invalid input prints `ERR <CODE>` and the engine keeps running.

Object fields: `id` (1..999999), `name`, `kind` (star|planet|galaxy|nebula),
`ra` (0..359999 mdeg), `dec` (-90000..90000 mdeg), `mag` (-30000..30000 mmag),
`const` (constellation token). Capacity is 512 objects.

## Commands
- `LOC <lat> <lon> <utc_min>` — observer latitude (-90000..90000), longitude
  (-180000..180000), UTC minutes (0..1439). Prints `OK LOC <lst_mdeg>` where
  `lst_mdeg = (utc_min * 250 + lon) mod 360000`.
- `ADD <id> <name> <kind> <ra> <dec> <mag> <const>` — prints `OK ADD <id>`.
- `DEL <id>` — prints `OK DEL <id>`.
- `UPD <id> <field> <value>` — field in `ra dec mag name kind const`; prints `OK UPD <id>`.
- `SEARCH <token>` — prefix match on name or constellation, exact match on kind,
  case-insensitive; prints `RESULT <count> <ids ascending>` (ids omitted when 0).
- `VISIBLE <min_alt> <max_mag>` — altitude computed from observer state and object
  coordinates, keep `alt >= min_alt` and `mag <= max_mag`; prints
  `VISIBLE <count> <ids by alt desc, id asc>`.
- `RANK <k>` — brightest `k` objects by `mag asc, id asc`; prints `RANK <count> <ids>`.
- `STATS` — `STATS count=<n> star=<a> planet=<b> galaxy=<c> nebula=<d>
  mean=<m> median=<m> brightest=<id|none>` (integer mean/median, truncation toward zero).
- `UNDO` — rolls back the most recent ADD/DEL/UPD (depth 64); `ERR NO_UNDO` if empty.

## Deterministic astronomy
`sin` and `cos` use the integer Bhaskara approximation on whole degrees scaled by
1e6. Hour angle is normalised to [-180000, 180000] mdeg. Altitude is reported as
`alt_mdeg = sin_alt * 57296 / 1000000` (truncating division), a monotone proxy for
the true altitude, so all four languages agree bit-for-bit.

## Error codes
`SYNTAX` (wrong token count), `ARG` (non-integer / bad token), `RANGE` (out of
bounds), `EXISTS` (duplicate id), `NOT_FOUND` (missing id), `FULL` (catalog at
capacity), `NO_UNDO` (empty history), `UNKNOWN` (unknown command).
