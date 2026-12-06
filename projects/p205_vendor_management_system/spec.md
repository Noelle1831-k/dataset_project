# Vendor Management System - line protocol

One command per line on stdin, one or more result lines on stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.

## Commands
- `ADD <id> <name> <tier> <score> <spend>` -> `OK ADD <id>`
  id int 1..1e9 unique, name 1..32 chars of [A-Za-z0-9_-], tier A|B|C,
  score 0..1000, spend 0..100000000.
- `UPD <id> <name|tier|score|spend> <value>` -> `OK UPD <id>` (same ranges)
- `DEL <id>` -> `OK DEL <id>`
- `REVIEW <id> <delta>` -> `OK REVIEW <id> <new_score>`
  delta in -500..500, score clamped into 0..1000.
- `TOP <k> [tier]` -> `TOP <n>` then n rows, score desc, spend desc, id asc.
- `LIST <tier>` -> `LIST <n>` then rows ordered by id asc.
- `ALERTS` -> `ALERTS <n>` then alert rows ordered by id asc (score < 500 or spend > 5000000).
- `REPORT` -> `REPORT <count> <total_spend> <avg_score> <median_score> <alert_count>`
  and `TIERS <A> <B> <C>`. avg_score is integer floor of sum/count,
  median uses the lower middle element of the ascending score list.
  An alert vendor has score < 500 or spend > 5000000.
- `UNDO` -> `OK UNDO`, or `ERR EMPTY` when no snapshot remains.
  Any mutation pushes a pre-state snapshot (max depth 64, oldest dropped).

Row format: `<id> <name> <tier> <score> <spend>`.

## Error codes (exit code stays 0)
`ERR SYNTAX` token count/shape, `ERR ARG` type or name/tier/field token,
`ERR RANGE` numeric bounds, `ERR DUP` duplicate id, `ERR NOTFOUND` missing id,
`ERR EMPTY` empty undo stack. Unknown command -> `ERR SYNTAX`.
