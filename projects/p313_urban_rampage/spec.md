# p313_urban_rampage — Urban Rampage CLI Engine

Deterministic stdin -> stdout tick simulation of a vigilante cleaning up a crime-ridden
city. All arithmetic is exact integer arithmetic (no floats anywhere on the output path).

## Global rules

* Blank lines are ignored. Lines are tokenized on runs of spaces/tabs.
* Unknown or malformed command -> `ERR <CODE>` on one line, process continues, exit 0.
* `QUIT` or EOF terminates the loop with exit code 0.
* Every successful command emits exactly one line (or a defined block of lines).

## State model

World: `INIT <seed> <capacity> <heat_limit>` resets everything.

* `capacity` — maximum number of districts that may be registered (1..64).
* `heat_limit` — city alertness ceiling (0..10000 basis points).
* `seed` — retained for deterministic flavor only; never drives any RNG.

A **district** is an entity:

| field | type | meaning |
|---|---|---|
| id | int | positive, unique, assigned by ADD or explicit |
| name | string | lowercase alnum/underscore token |
| heat | int | 0..10000 alertness of the district |
| crew | int | vigilantes assigned, 0..999 |
| crimes | int | cleared crime count, 0..1e6 |
| level | int | 1..9 threat tier |

A **log entry** records every successful mutating command so `UNDO` can replay the inverse
(all mutations are individually invertible because each one is a small delta set).

## Commands

### INIT `<seed> <capacity> <heat_limit>`
Reset world and history. Errors: `ERR INIT_ARGS` (parse/negative), `ERR INIT_RANGE`.
Emit `OK INIT <capacity> <heat_limit>`.

### ADD `<id> <name> <heat> <crew> <crimes> <level>`
Register a district. Errors: `ERR ADD_ARGS`, `ERR DUP_ID`, `ERR BAD_NAME`,
`ERR RANGE`, `ERR CAPACITY`. Emit `OK ADD <id>`.

### ACT `<id> <kind> <magnitude>`
`kind` in {`raid`, `stealth`, `bribe`, `recruit`, `patrol`}. Deltas:

* `raid` — crimes += magnitude, heat += magnitude*3, crew -= 1 (clamped at 0)
* `stealth` — crimes += magnitude*2, heat -= magnitude*2 (clamped at 0)
* `bribe` — heat -= magnitude*5 (clamped at 0), crimes unchanged, crew unchanged
* `recruit` — crew += magnitude (clamped at 999), heat += 1
* `patrol` — heat -= magnitude (clamped at 0), crimes += 1

After applying, if heat > heat_limit emit a second line `ALERT <id> <heat>`, else emit
`OK ACT <id> <heat> <crimes> <crew>`.
Errors: `ERR ACT_ARGS`, `ERR NO_ID`, `ERR KIND`, `ERR MAGNITUDE`.

### UNDO `<n>`
Revert the last `n` successful mutations (1..64). Each mutation restores exact prior field
values. `UNDO` may not undo an `INIT`. Errors: `ERR UNDO_ARGS`, `ERR UNDO_RANGE`,
`ERR UNDO_EMPTY`. Emit `OK UNDO <applied> <remaining>`.

### QUERY `<mode> [args]`
* `QUERY id <id>` -> `D <id> <name> <heat> <crew> <crimes> <level>`
* `QUERY name <name>` -> same shape, `ERR NO_ID` if absent
* `QUERY heat <lo> <hi>` -> header `LIST <count>` then ascending-id rows `D ...`
* `QUERY crimes <min>` -> header + rows with crimes >= min
* `QUERY level <lv>` -> header + rows at exactly that level
Errors: `ERR QUERY_ARGS`, `ERR QUERY_MODE`, `ERR RANGE`.

### RANK `<k> <key>`
Top-`k` districts sorted by `key` in {`heat`, `crimes`, `crew`, `level`}.
Order: key descending, then `crimes` descending, then id ascending (total deterministic).
Emit `RANK <count>` then `R <pos> <id> <key_value> <crimes>`. Errors: `ERR RANK_ARGS`,
`ERR RANK_KEY`, `ERR RANK_K`.

### STATS
Emit `STATS <districts> <total_heat> <total_crimes> <total_crew> <mean_heat> <median_heat> <max_level>`
where mean/median use floor integer division on non-negative values, median of an even
count is the floor mean of the two middle elements (sorted by id-ascending values).

### STATE
Emit `STATE <districts> <capacity> <heat_limit> <history_depth> <tick>`.
`tick` increments by one per successful mutating command (ADD or ACT).

## Error codes
`ERR INIT_ARGS`, `ERR INIT_RANGE`, `ERR ADD_ARGS`, `ERR DUP_ID`, `ERR BAD_NAME`,
`ERR RANGE`, `ERR CAPACITY`, `ERR ACT_ARGS`, `ERR NO_ID`, `ERR KIND`,
`ERR MAGNITUDE`, `ERR UNDO_ARGS`, `ERR UNDO_RANGE`, `ERR UNDO_EMPTY`,
`ERR QUERY_ARGS`, `ERR QUERY_MODE`, `ERR RANK_ARGS`, `ERR RANK_KEY`,
`ERR RANK_K`, `ERR NO_INIT`, `ERR STATS_ARGS`, `ERR STATE_ARGS`, `ERR UNKNOWN_CMD`.
