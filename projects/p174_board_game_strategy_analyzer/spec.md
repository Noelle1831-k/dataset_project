# p174_board_game_strategy_analyzer — Spec

## Protocol
Pure stdin -> stdout. One command per line, whitespace-separated tokens.
Blank lines are ignored. `QUIT` or EOF exits with code 0.
All errors print `ERR <CODE>` on stdout and keep exit code 0.

## Domain model
A *strategy* is a named plan executed on a board. Each strategy record:
`id` (positive int, unique), `name` (token, no spaces), `lane` (0..3),
`power` (int 0..10000), `games` (int >= 0), `wins` (int >= 0, <= games),
`turns` (int >= 0 total turns spent).

## Commands

### INIT `<lanes>` `<capacity>`
Reset engine. `lanes` in 1..8, `capacity` in 1..4096. Clears all records,
statistics, and history. Output `OK INIT <lanes> <capacity>`.
Re-INIT is always legal.

### ADD `<id>` `<name>` `<lane>` `<power>`
Create a strategy. Errors: `ERR DUP_ID` if id exists, `ERR CAPACITY` if full,
`ERR ARG` on bad syntax/type/range. Output `OK ADD <id>`.

### MOVE `<id>` `<lane>` `<power_delta>` `<turns>`
Apply a turn action to an existing strategy: change lane (0..3), add signed
power delta (-10000..10000, result clamped to 0..10000), increment turns
by `turns` (0..1000) and increment `games` by 1. A win is recorded when the
post-action power is `>= 5000` and the target lane differs from the source
lane. Output `OK MOVE <id> <win|loss> <power>`.
Errors: `ERR NO_ID`, `ERR ARG`, `ERR FROZEN` (see FREEZE-like rule: a
strategy with games >= 500 is frozen).

### EVAL `<id>`
Compute the strategy score:
`score = (wins*10000 // games if games>0 else 0) + power // 100 + turns // 50`.
Output `OK EVAL <id> <score> <winrate_bp>` where
`winrate_bp = wins*10000 // games` (0 when games == 0), both non-negative
integer divisions. Errors: `ERR NO_ID`.

### QUERY `<lane|ALL>` `<min_power>` `<max_power>`
List matching strategies ordered by power descending then id ascending
(deterministic multi-key tie-break), one per line:
`ROW <id> <name> <lane> <power> <games> <wins> <turns>`.
Then a terminator `END <count>`. Errors: `ERR ARG` if lane invalid or
min > max or min/max outside 0..10000.

### STATS
Global aggregate over all live strategies. Prints exactly:
```
STATS <total> <games> <wins> <winrate_bp> <mean_power> <median_power> <max_power> <min_power>
```
`winrate_bp = wins*10000 // games` (0 if games==0).
`mean_power = sum(power) // total` (0 if total==0, non-negative division).
`median_power`: sort powers ascending; odd -> middle; even -> floor average
of the two middles; 0 if empty.

### DEL `<id>`
Delete a strategy, push an undo record. Output `OK DEL <id>`.
Errors: `ERR NO_ID`.

### STATE `<id>`
Print `STATE <id> <name> <lane> <power> <games> <wins> <turns> <score>`.
`score` is the EVAL score formula. Errors: `ERR NO_ID`.

### UNDO `<k>`
Roll back the last `k` (1..64) mutating actions (ADD/MOVE/DEL).
If `k` exceeds recorded history, roll back everything recorded and print
`OK UNDO <applied>` with the number actually applied. Errors: `ERR ARG`
if k invalid. History is capped at 256 entries (oldest dropped).

### QUIT
Print `BYE` and exit 0. EOF also exits 0 (no BYE on EOF).

## Determinism
No clocks, no RNG, no external I/O. All arithmetic is non-negative integer
floor division. Tie-breaking is always ascending id or lexicographic name.
