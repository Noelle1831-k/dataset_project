# Data Anomaly Detector — CLI Spec

Line protocol on stdin; one command per line; blank lines ignored; `EOF` or `QUIT` exits 0.
Every response goes to stdout. Errors print `ERR <CODE>` and the process keeps running.

## State
- Capacity `CAP = 500` records. Each record: `id` (1..16 chars of `[A-Za-z0-9_-]`) and
  integer `value` in `[-100000, 100000]`.
- History stack holds inverse operations for the last 200 mutations.

## Commands
| Command | Effect | Success output |
|---|---|---|
| `ADD <id> <value>` | insert new record | `OK <count>` |
| `SET <id> <value>` | overwrite value of existing record | `OK <count>` |
| `DEL <id>` | remove record | `OK <count>` |
| `BATCH <n> <id1> <v1> ... <idn> <vn>` | atomic upsert of n entries (1..100) | `OK <count>` |
| `UNDO` | revert last mutation (single history entry for a batch) | `OK <count>` |
| `LIST [<min> <max>]` | range scan, sorted by value asc then id asc | `COUNT <m>` + m lines `<id> <value>` |
| `STATS` | aggregates | `STATS <n> <sum> <min> <max> <mean> <median> <mad> <p10> <p90>` |
| `ANOM <alpha> <k>` | MAD anomaly detection, ranked | `ANOM <found> <shown>` + lines `<id> <value> <score>` |

`STATS` on an empty store prints `STATS 0 0 0 0 0 0 0 0 0`.
`ANOM` on an empty store prints `ANOM 0 0`.

## Detection math (integer only)
`median` = middle element of values sorted ascending, or truncating integer mean of the two
middle elements for even counts. `mad` = median of `abs(value - median)`. `den = mad` when
`mad > 0` else `1`. `score = (abs(value - median) * 1000) / den` (truncating, operands
non-negative). A record is an anomaly when `score >= alpha`. Anomalies are ranked by score
descending, then id ascending; at most `k` are printed.

## Error codes
`ERR CMD` unknown command · `ERR SYNTAX` wrong token count / malformed batch ·
`ERR TYPE` non-integer numeric token · `ERR RANGE` value or parameter out of bounds ·
`ERR DUP_ID` ADD on existing id · `ERR NO_ID` SET/DEL on missing id ·
`ERR CAP` capacity exceeded · `ERR EMPTY` UNDO with empty history.

## Limits
`alpha` in `[1, 10000]`; `k` in `[1, 100]`; `LIST` bounds in `[-100000, 100000]` with
`min <= max`; `BATCH n` in `[1, 100]`.
