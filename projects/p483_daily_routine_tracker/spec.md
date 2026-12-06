# Daily Routine Tracker — CLI protocol

Line oriented stdin -> stdout engine. Every command is one line; blank lines are
ignored, `QUIT` or EOF exits with status 0. Successful commands print `OK ...`
or a data line; every rejected command prints exactly `ERR <CODE>` on stdout and
the session continues.

## Entities

A routine has: `id` (1..16 chars, letters/digits/underscore), `name` (1..32
printable non-space chars), `duration` (1..1440 minutes), `priority` (1..5),
`energy` (1..100), plus tracked counters `ok`, `skip`, `streak` and
`total_min`.

## Commands

- `ADD <id> <name> <duration> <priority> <energy>` -> `OK ADD <id>`
- `UPD <id> <duration> <priority> <energy>` -> `OK UPD <id>`
- `DEL <id>` -> `OK DEL <id>`
- `LOG <id> <OK|SKIP> <actual_min>` -> `OK LOG <id> <streak>`
  `OK` increments `ok`, `streak` and `total_min`; `SKIP` increments `skip` and
  resets `streak` to 0.
- `UNDO` -> `OK UNDO <OP>` restoring the state before the most recent state
  mutation (ADD/UPD/DEL/LOG). History keeps at most 40 frames. Empty history ->
  `ERR EMPTY`.
- `LIST` -> one `ITEM <id> <name> <duration> <priority> <energy> <ok> <skip> <streak>`
  line per routine, ordered by priority desc, duration asc, id asc; when empty
  exactly `LIST EMPTY`.
- `TOP <k>` -> `TOP <n> <id> <score> ...` where
  `score = priority*1000 + energy*10 + ok*25 - skip*15`, ordered by score desc,
  duration asc, id asc; `n = min(k, count)`.
- `SEARCH <substr>` -> `SEARCH <n> <id> ...` for names containing `substr`
  (case sensitive), ids ascending; empty result line `SEARCH 0`.
- `PLAN <budget>` -> `PLAN <value> <used> <count> <id,id,...>` choosing routines
  whose durations fit `budget` (0..1440) maximising `priority*100 + energy`.
  Ties prefer skipping the higher id, so reconstruction is canonical. Empty
  selection prints `PLAN 0 0 0 -`.
- `STATS` -> `STATS <count> <total_min> <avg_min> <ok> <skip> <best_streak> <best_id>`
  with integer floor mean and `-` for missing best id.

## Error codes

`ERR SYNTAX` unknown/empty command; `ERR ARGS` wrong token count or malformed
integer; `ERR RANGE` integer outside its domain; `ERR ID` malformed id;
`ERR NAME` malformed name; `ERR DUP` duplicate id; `ERR MISS` unknown id;
`ERR EMPTY` undo on empty history.

All arithmetic is integer only; no floating point, clocks, randomness or file
I/O. Identical inputs yield byte identical output in every language.
