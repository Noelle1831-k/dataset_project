# Board Game Strategy Tracker — CLI Contract

Pure stdin -> stdout line protocol. Blank lines are ignored. Every command is
case-insensitive (tokens are upper-cased before dispatch) and prints exactly one
result. Invalid input never crashes the engine: it prints `ERR <CODE>` and
execution continues with exit code 0.

## State

A session records a game profile plus an ordered set of *plays*. A play has:
`id` (token), `name` (token), `points` (signed int), `risk` (int), `turn`
(auto-assigned, strictly increasing, unique).

Limits: at most 10000 live plays, token length 1..32, `target` 0..1000000,
`max_turns` 1..100000, `points` -100000..100000, `risk` 0..1000.

## Commands

* `INIT <name> <target> <max_turns>` -> `OK INIT <name> <target> <max_turns>`
* `ADD <id> <name> <points> <risk>` -> `OK ADD <id> <turn>`
* `UPD <id> <points> <risk>` -> `OK UPD <id>`
* `DEL <id>` -> `OK DEL <id>`
* `UNDO <k>` -> `OK UNDO <k>`  (reverts the last k recorded mutations, LIFO)
* `QUERY <min_pts> <max_pts> <max_risk>` -> `Q <count>` then
  `<id> <name> <points> <risk> <turn>` per play, `id` ascending
* `TOP <k> <mode>` -> `T <count>` then `<rank> <id> <name> <points> <risk> <turn> <key>`
  * mode `points`: key = points, descending
  * mode `score`:  key = points*10 - risk*3, descending
  * mode `risk`:   key = risk, ascending
  * ties: `turn` ascending, then `id` ascending
* `STATS` -> `ST <count> <sum_pts> <mean> <median> <min> <max> <sum_risk> <eval> <grade>`
  then `CFG <name> <target> <max_turns> <turns_used> <free_slots>`
  `mean`/`median` truncate toward zero. `eval = sum_pts*5 - sum_risk*2 + count*10`.
  Grade: `S` >= 500, `A` >= 300, `B` >= 100, `C` >= 0, `D` < 0, `N` when empty.

## Error codes

`ERR SYNTAX` (bad arity / unknown command), `ERR ARG` (non-integer),
`ERR RANGE` (out of bounds), `ERR TOKEN` (malformed identifier),
`ERR NO_SESSION`, `ERR INIT` (already initialised / not initialised),
`ERR DUP`, `ERR NOT_FOUND`, `ERR CAP` (play capacity reached),
`ERR MODE`, `ERR UNDO` (k larger than recorded history).

`QUIT` and EOF both terminate with exit code 0.
