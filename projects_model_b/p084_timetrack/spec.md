# TimeTrack Line Protocol

All input is read from stdin, one command per line; blank lines are ignored.
Every accepted or rejected command finishes with exit status 0. `EXIT`, `QUIT`,
or EOF terminates the session.

## Entities
An activity has `id` (1..12 chars: A-Z, 0-9, `_`, `-`), `category`
(2..8 chars: A-Z only), and `minutes` (1..1440). IDs are unique. At most 2000
activities may be active. Removed activities are forgotten but remain in
journal snapshots.

## Commands
- `ADD <id> <category> <minutes>` -> `OK ADD <id> <category> <minutes>`
- `UPDATE <id> <minutes>` -> `OK UPDATE <id> <old> <new>`
- `REMOVE <id>` -> `OK REMOVE <id> <minutes>`
- `QUERY [category=C] [min=N] [max=N] [sort=id|minutes|category] [order=asc|desc] [limit=N]`
  -> `RESULT <matched>` then up to `limit` rows `ROW <id> <category> <minutes>`.
  Bounds are inclusive; defaults are min=0, max=1000000, sort=id, order=asc,
  limit=10000. Ties on minutes/category use ascending id.
- `REPORT [category=C]` -> `REPORT <count> <total> <mean> <median> <p90> <max> <min>`.
  Mean is floor(total/count), even-count median is floor((a+b)/2), p90 is the
  nearest-rank 90th percentile. Empty reports print seven zeroes.
- `LEADERBOARD <k>` -> `BOARD <returned> <category_count>` then
  `CAT <category> <total> <count>` rows ordered by total descending, category
  ascending. `k` is 1..1000.
- `ROLLBACK <n>` undoes the last n successful mutations by restoring snapshots
  -> `OK ROLLBACK <applied> <history_remaining>`. If n exceeds history, all
  available snapshots are restored.
- `EXIT` / `QUIT` -> stop with no output.

## Errors
Errors are single lines: `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`,
`ERR RANGE`, `ERR LIMIT`, or `ERR UNKNOWN`. Invalid input never aborts the
session. Numeric parsing is ASCII-only and capped at nine digits for parity.
