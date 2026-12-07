# Jigsaw Mania — deterministic board manager

Pure stdin/stdout line protocol. Blank lines are ignored. `EXIT` or `QUIT` ends with code 0.
Every malformed line prints exactly one `ERR <CODE>` line and leaves all state unchanged.

## Entities
A board has `id`, `difficulty` in 1..5, and `pieces` in 4..1000. Mutable counters are
`placed`, `moves`, `elapsed` and `hints` (non-negative integers). Status is `active`
while `placed < pieces`, otherwise `complete`. Counters may only increase.

Completion score is `max(0, pieces*100 + difficulty*50 - elapsed*2 - moves*3 - hints*25)`.
Progress is `(placed*10000)/pieces` using integer floor division.

## Commands
- `REGISTER id difficulty pieces` — create an active board. Duplicate ids print `ERR DUPLICATE`.
- `UPDATE id key=value...` — keys are `placed`, `moves`, `elapsed`, `hints`; at least one is
  required. Values may not decrease and `placed <= pieces`. Prints the board and, on completion,
  `ALERT id=<id> code=COMPLETE`.
- `REMOVE id` — delete a live board. Missing ids print `ERR NOT_FOUND`.
- `ROLLBACK n` — restore the state before the last `n` mutations. `n` must be a positive
  integer no larger than the journal depth; otherwise `ERR RANGE`.
- `FILTER [difficulty=d] [status=s] [min_pieces=n] [max_pieces=n]` — list matching boards
  sorted by id, followed by `TOTAL count=... complete=... avg_progress_bp=... median_score=...`.
  No matches print `EMPTY`.
- `LEADERBOARD [top=k]` — completed boards only, sorted by score descending, elapsed and
  moves ascending, then id ascending. Default `top=10`, range 1..100. Each row is
  `RANK pos=<i> id=<id> score=<s> elapsed=<e> moves=<m>`. No rows print `EMPTY`.
- `EXIT` / `QUIT` — terminate without output.

Board rendering: `BOARD id=<id> difficulty=<d> pieces=<p> placed=<n> moves=<n> elapsed=<n> hints=<n> status=<s> score=<n> progress_bp=<n>`.

## Error codes
`SYNTAX`, `ARG`, `RANGE`, `DUPLICATE`, `NOT_FOUND`, `UNKNOWN`. All errors exit 0.
