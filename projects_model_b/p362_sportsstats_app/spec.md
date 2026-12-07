# SportsStats App — Model B specification

Pure stdin to stdout. One command per line; blank lines are ignored. The process exits
with code 0 on EOF, `EXIT`, or `QUIT`. Invalid commands print one `ERR ...` line and do
not stop the process. All arithmetic is exact, non-negative integer arithmetic.

## Commands

- `REGISTER id=<id> name=<name> sport=<sport> team=<team> rating=<1..100>`
- `RECORD id=<id> points=<0..200> assists=<0..100> minutes=<1..120> result=<win|loss|draw>`
- `UPDATE id=<id> [name=<name>] [team=<team>] [rating=<1..100>]` (at least one field)
- `REMOVE id=<id>`
- `ROLLBACK steps=<0..history>`
- `LEADERBOARD metric=<impact|points|assists|minutes|efficiency> top=<1..50> [sport=<sport>] [min_games=<0..1000>]`
- `REPORT id=<id>`
- `REPORT scope=summary [sport=<sport>] [min_games=<0..1000>]`
- `EXIT` or `QUIT`

Identifiers use ASCII letters, digits, `_`, and `-`. Player ids are 1–16 characters;
names and teams are 1–24 characters. Sports are `basketball`, `football`, `tennis`,
and `running`.

## Derived metrics

- `impact = points*2 + assists*3 + wins*5 + rating`
- `efficiency = (points + 2*assists + 3*wins)*100 / minutes` using integer floor
  division, with minutes always positive for recorded players.
- Leaderboard order is descending metric value, then ascending player id.
- Summary mean is floor(total_impact/count); median and p90 use the nearest-rank index
  `(count-1)*p/100` over sorted values.

## State and rollback

A snapshot is captured before every successful `REGISTER`, `RECORD`, `UPDATE`, or
`REMOVE`. `ROLLBACK steps=n` restores the snapshot from n mutations ago and discards
those n snapshots. `steps=0` is a successful no-op. Failed commands never change state
or history.

## Output

Success lines begin with `OK`; reports begin with `PLAYER`, `SUMMARY`, or ranked rows.
Ranked output is a `LEADERBOARD ...` header, one `rank=<n> id=... name=... team=...
value=<n>` row per selected player, and a final `END count=<n>` line. Summary output
ends with `END`. Errors use `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR ROLLBACK`, or `ERR EMPTY`, followed by a compact detail token.
