# TeamBuilder CLI — behavioural contract

Pure `stdin` -> `stdout` line protocol. One command per line, tokens separated by
spaces. Blank lines are ignored. `QUIT` or end of input exits with code `0`.
Every invalid input answers a single `ERR <CODE>` line and never terminates the
process. All arithmetic is exact non-negative integer arithmetic; all output
numbers are plain decimal integers (no floats, no rounding).

## State
* `budget` — integer credits, starts at 0 until `INIT`.
* `tick` — integer turn counter, starts at 0.
* `roster` — up to `CAPACITY = 32` athletes:
  `id` (1..9999, unique), `name` (1..16 chars, `[A-Za-z0-9_]`),
  `role` in `FWD|MID|DEF|GK`, `cost` (0..10000), `skill` (0..100), `matches` (>=0).
* `matches` — append-only match log entries `(tick, opp_power, opp_def, ours,
  theirs, result, points)`.
* `history` — bounded stack (depth 64) of full state snapshots for `UNDO`.
* `log` — action log entries `(seq, tick, command, argument)`.

`INIT` clears roster, match log, action log and undo history.

## Commands

### INIT <budget>
`budget` integer `0..1000000`. Full reset. -> `OK INIT budget=<b>`

### SCOUT <id> <role> <cost> <skill> [name]
Creates an athlete and debits `cost` from budget. Name defaults to `P<id>`.
Error precedence: `ERR SYNTAX` (arity/name), `ERR RANGE` (non-integer or out of
range id/cost/skill), `ERR ROLE`, `ERR DUP_ID`, `ERR CAPACITY`, `ERR BUDGET`.
Success increments tick -> `OK SCOUT <id> budget=<remaining>`

### TRAIN <id> <units>
`units` integer `1..20`; fee is `units * 2` credits, charged even when skill is
already capped. Per unit the gain is `1 + (100 - skill) // 25` applied
sequentially, skill clamped at `100`. Errors: `ERR SYNTAX`, `ERR RANGE`,
`ERR NO_ID`, `ERR BUDGET`. Success increments tick ->
`OK TRAIN <id> skill=<new> cost=<fee>`

### CUT <id>
Removes the athlete and refunds `cost * 2 // 5` credits.
Errors: `ERR SYNTAX`, `ERR RANGE`, `ERR NO_ID`. Increments tick ->
`OK CUT <id> refund=<refund>`

### MATCH <opp_power> <opp_def>
Both integers `1..100`. Requires a non-empty roster (`ERR EMPTY`).
`atk` = weighted mean skill of FWD(3)/MID(2); `def` = weighted mean of
DEF(2)/GK(3); a missing group scores 0.
`ours = (atk * 3) // (opp_def + 60)`, `theirs = (opp_power * 3) // (def + 60)`.
`WIN` earns 3 points and 50 credits, `DRAW` 1 point and 20 credits, `LOSS`
0 points and 5 credits. Every roster athlete gains one `matches`.
Errors: `ERR SYNTAX`, `ERR RANGE`, `ERR EMPTY`. Increments tick ->
`OK MATCH ours=<g> theirs=<g> result=<WIN|DRAW|LOSS> points=<p> budget=<b>`

### UNDO
Restores the snapshot taken before the most recent successful mutation (budget,
tick, roster, match log and action log) and pops it.
`ERR UNDO` when the stack is empty. -> `OK UNDO <cmd> <arg>`

### STATE <sub> [arg]
* `STATE LIST [role]` — athletes by ascending id, optional role filter;
  lines `ATHLETE <id> <name> <role> <cost> <skill> <matches>`, then `END <n>`.
* `STATE SHOW <id>` — one `ATHLETE ...` line, or `ERR NO_ID`.
* `STATE TOP <k>` — `k` in `1..32`; ranking key `skill*3 + matches*2`
  descending, tie-break skill descending then id ascending;
  lines `RANK <pos> <id> <name> <rating>`, then `END <n>`.
* `STATE STATS` — `STATS budget=<b> tick=<t> roster=<n> wins=<w> draws=<d>
  losses=<l> points=<p> mean_skill=<m> median_skill=<md> top_skill=<mx>
  spent=<s>`; `mean_skill` is floor average, `median_skill` is the middle
  element (odd n) or floor average of the two middle elements (even n),
  `spent` is the summed `cost` of the current roster.
* `STATE HISTORY` — `LOG <seq> <tick> <cmd> <arg>` per recorded action, then
  `END <n>` (`arg` is `-` when absent).
Invalid subcommand, bad arity or bad role -> `ERR SYNTAX` / `ERR ROLE` /
`ERR RANGE`.

## Error codes
`SYNTAX`, `ROLE`, `RANGE`, `DUP_ID`, `NO_ID`, `CAPACITY`, `BUDGET`, `EMPTY`,
`UNDO`.
