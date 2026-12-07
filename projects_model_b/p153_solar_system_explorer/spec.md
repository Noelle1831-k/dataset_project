# Solar System Explorer — Model-B specification

The engine is a deterministic stdin/stdout line protocol. It starts with an empty
catalog and keeps a linear undo journal for every accepted mutation.

## Line grammar

`COMMAND key=value key=value ...` — duplicate keys, malformed tokens, unknown
keys, and invalid values return a stable `ERR CODE` line. Blank lines are ignored.
`EXIT` or `QUIT` (without arguments) ends the process with status 0.

## Commands

- `REGISTER id=<id> name=<name> kind=<star|planet|moon|dwarf|comet> parent=<id|-> orbit_km=<n> radius_km=<n> period_days=<n>`
- `UPDATE id=<id> field=<name|kind|parent|orbit_km|radius_km|period_days> value=<v>`
- `REMOVE id=<id>`
- `INSPECT id=<id>`
- `FILTER [kind=<kind>] [parent=<id>] [sort=orbit|radius|period|name] [order=asc|desc] [limit=<n>]`
- `LEADERBOARD metric=<radius|orbit|period> [top=<n>] [kind=<kind>] [parent=<id>]`
- `ROLLBACK steps=<n>`

Integers are non-negative and bounded: orbit `0..10000000000`, radius
`1..10000000`, period `0..1000000`. A star must use `parent=-`; every other body
must name an already registered parent. Parent changes may not create cycles and
a body with live children cannot be removed.

## Deterministic output

Mutations answer with `OK <VERB> id=<id>`. `INSPECT` answers an `ENTITY` line
including `children=`. `FILTER` starts with `COUNT <n>` and then one `BODY` line
per item. `LEADERBOARD` starts with `COUNT <n>`, prints `RANK ...` rows in
descending metric order, and ends with one `STATS` line using integer means,
lower medians, and nearest-rank p90 values. Ties are broken by ascending id.
Numeric formatting is always base-10 integer text.
