# Data Summarizer (Model B)

A deterministic integer-only line-protocol engine for a collection of observations.
Each observation has an integer id, a group, a non-negative integer value, and a tag.
Commands are case-insensitive; parameters are `key=value`; blank lines are ignored.
`EXIT`, `QUIT`, and EOF terminate with status 0. Invalid input prints one `ERR CODE`.

## Domain
- id: 1..1000000, unique
- group/tag: 1..12 ASCII letters, digits, or underscore
- value: 0..1000000
- version: the revision of the currently restored state

## Commands
- `ADD id group value tag` -- create; duplicate id is `ERR DUPLICATE`.
- `UPDATE id group value tag` -- replace; missing id is `ERR NOT_FOUND`.
- `REMOVE id` -- delete; missing id is `ERR NOT_FOUND`.
- `ROLLBACK [steps]` -- restore up to `steps` prior mutations (default 1).
- `FILTER [group=g] [tag=t] [min=n] [max=n] [sort=id|value|group|tag] [limit=n]`
- `SUMMARY [group=g] [tag=t]`
- `LEADERBOARD [k=n] [min_count=n]` -- groups by mean descending, then name ascending.

Numeric answers use non-negative integer floor division. Median is the lower middle
average floor. Mode ties choose the smallest value. Tag shares use basis points.

## Output
Mutations: `OK ADD|UPDATE|REMOVE id=... ... revision=...`
Rollback: `OK ROLLBACK restored=... revision=...`
Filter: `FILTER matched=... shown=...`, `ROW ...` lines, `END`.
Summary: `SUMMARY count=... min=... max=... range=... mean=... median=... mode=...`,
`GROUP name=... count=... mean=... median=... mode=...`,
`TAG name=... count=... share_bp=...`, `END groups=... tags=...`.
Leaderboard: `LEADERBOARD groups=...`, `RANK pos=... group=... count=... mean=... median=...`, `END`.
