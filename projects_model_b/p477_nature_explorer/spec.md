# Nature Explorer — headless field-log engine (Model B)

Deterministic `stdin` -> `stdout` line protocol. Blank lines are ignored; `EOF`,
`EXIT` and `QUIT` terminate with exit code 0. Every malformed request prints a
single `ERR <CODE>` line and keeps the session alive.

## Commands

| Command | Arguments | Effect |
| --- | --- | --- |
| `SPECIES` | `sid name kind habitat rarity` | catalogue a plant/animal |
| `OBSERVE` | `oid sid count conf weather` | log a scored sighting |
| `UPDATE` | `oid` + any of `count`, `conf`, `weather` | revise a sighting |
| `REMOVE` | `oid` | drop a sighting |
| `ROLLBACK` | `n` | undo the last `n` mutations |
| `LEADERBOARD` | `n` + optional `habitat`, `kind` | ranked species table |
| `REPORT` | optional `habitat`, `kind`, `min_conf`, `max_conf` | aggregate rollup |

Arguments are `key=value` tokens: `sid`, `oid` and `name` are 1..16 ASCII
alphanumerics plus `_`/`-`; `kind` is `animal|plant`; `habitat` is
`desert|forest|grassland|pond|reef|tundra`; `weather` is
`cloudy|foggy|rainy|sunny`; `rarity` 1..5, `count` 1..99, `conf` 0..100,
leaderboard `n` 1..50, rollback `n` 1..2048. Unknown, repeated or missing keys
are rejected.

## Scoring

`points = (rarity * count * conf) // 100` — non-negative integer floor, so all
four language runtimes agree exactly. Aggregates never emit floats:
`mean_conf_bp = (sum(conf) * 100) // observations`, `median_conf` is the middle
value (floor of the two middles for an even count), `p90_conf` is the element at
index `ceil(9 * n / 10) - 1`, clamped to `n - 1`.

## Ordering and rollback

Leaderboard rows sort by `points desc, rarity desc, sid asc` and emit
`RANK pos=<i> sid=<sid> name=<name> points=<p> observations=<c>`. Undo history
is a LIFO journal capped at 2048 entries; `ROLLBACK` replays inverses and
reports `OK ROLLBACK undone=<n> depth=<remaining>`. Error vocabulary:
`SYNTAX`, `BAD_ARG`, `UNKNOWN_CMD`, `DUP`, `NOTFOUND`, `RANGE`, `EMPTY`,
`LIMIT`.
