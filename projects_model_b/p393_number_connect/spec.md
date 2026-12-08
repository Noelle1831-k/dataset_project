# p393_number_connect — Number Connect (Model-B)

Deterministic stdin -> stdout puzzle engine. A board holds numbered tiles; players
chain them into ordered paths. All state is integer, all ordering is total.

## Protocol
One command per line; blank lines ignored. `EXIT` / `QUIT` / EOF end with code 0.
Invalid input prints one `ERR <CODE>` line and never aborts the session.

## Commands
- `INIT <cap>` — reset board, capacity `cap` in 1..4096. Prints `OK INIT <cap>`.
  Re-INIT clears tiles, paths and journal.
- `ADD <id> <num> <x> <y>` — register tile. `id` 1..9999 unique, `num` 1..999,
  `x`/`y` in -500..500. Prints `OK ADD <id>` or `ERR DUP` / `ERR FULL`.
- `LINK <id> <next_id>` — extend a path with `next_id` whose `num` must equal
  predecessor `num + 1`. Prints `OK LINK <id> <len> <score>`.
  Errors: `ERR NOENT` (missing tile), `ERR CHAIN` (number mismatch),
  `ERR USED` (tile already claimed), `ERR SELF` (same id).
- `UNDO <n>` — replay journal backwards `n` steps (1..64). Prints `OK UNDO <n> <rev>`.
- `FILTER <min_num> <max_num> <min_len>` — list live paths inside numeric window
  with length >= min_len, ordered by `score desc, head asc, len desc`.
- `RANK <k>` — top-k paths by the same total order, `OK RANK <shown>`.
- `STATS` — rollup: tiles, paths, links, mean/median/p90 length, best score.
- `INSPECT <id>` — tile detail plus its path head/position, or `ERR NOENT`.

## Scoring (integer only)
Path of length `L`, gap sum `G = sum(|x_i - x_i-1| + |y_i - y_i-1|)`:
`score = 1000 * (L - 1) + 40 * (L - 1) * (L - 1) - G`, floored at 0.
Ties break on head id asc, then length desc, then head num asc.

## Error codes
`ERR SYNTAX`, `ERR RANGE`, `ERR NOENT`, `ERR DUP`, `ERR FULL`, `ERR CHAIN`,
`ERR USED`, `ERR SELF`, `ERR EMPTY`, `ERR STATE`.
