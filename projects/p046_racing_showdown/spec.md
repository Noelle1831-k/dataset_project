# Racing Showdown - CLI specification

Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` exits 0, EOF exits 0.
Every error prints one line `ERR <CODE>` and does NOT change state.

## Domain model
A car is registered into the garage:
`CAR <id> <class> <power> <grip> <weight>`
- `id`: 1..12 chars, alnum/underscore, unique.
- `class`: one of `stock`, `rally`, `formula`.
- Attributes are integers 1..999.

Track section for a race:
`RACE <car_id> <track_len> <obstacles> <powerups>`
Simulate lookup-free deterministic ticks over `track_len` metres. Stats derived from
effective attributes (base + upgrades) as described below.

Effective attributes:
```
power_eff = power + 2*upgrade_level + (formula class ? 3*upgrade_level : 0)
grip_eff  = grip  + 1*upgrade_level
mass_eff  = weight - 2*upgrade_level   (min 1)
```
Tick model (per metre step m = 1..track_len):
- `base = 40 + power_eff * 3 - mass_eff` (m/s units in integer millimetres per tick)
- obstacle at index `m % obstacles == 0` (when obstacles >= 2) subtracts `obstacle_penalty = obstacle_index_sum`? no:
  penalty is `(m / obstacles)` floored plus `obstacles` itself.
- powerup at `m % powerups == 0` (when powerups >= 2) adds `powerup_boost = grip_eff + 2`.
- Every tick also gains `grip_eff % 7` as micro-advantage.

Total per tick is clamped: `max(1, base - penalty_if_any + boost_if_any + grip_eff % 7)`.

The race finishes when cumulative distance >= `track_len * 100`. The number of ticks
used is the **time**. Lower time is better.

Score for ranking a race result:
`score = 10000 - time * 7 + (track_len / 10)` integer division truncated, non-negative.

## Commands

### CAR <id> <class> <power> <grip> <weight>
Register a car. Duplicate id -> `ERR DUP_CAR`. Bad class -> `ERR BAD_CLASS`.
Out-of-range attributes -> `ERR BAD_ATTR`. Bad id -> `ERR BAD_ID`.
Success: `OK CAR <id> <class>`.

### UPGRADE <id> <level_delta>
Increase upgrade level by delta 1..5 (cumulative cap 20). Unknown id -> `ERR NO_CAR`.
Bad delta -> `ERR BAD_ARG`. Cap reached -> `ERR CAP`. Success: `OK UPGRADE <id> <level>`.

### RACE <id> <track_len> <obstacles> <powerups>
Simulate and record a race entry. track_len 100..2000, obstacles 0..40, powerups 0..40.
Unknown id -> `ERR NO_CAR`. Out of range -> `ERR BAD_ARG`.
Success: `OK RACE <id> time=<t> score=<s> dist=<d>`.
Race entries are appended to the timeline (undoable).

### FEAT <id> <feat_name>
Apply a one-shot feat to a registered car; recorded on the timeline.
feat_name in `nitro`, `drift`, `slipstream`.
- nitro: +2 power (cap 999), costs 1 feat slot.
- drift: +2 grip (cap 999).
- slipstream: +1 power and +1 grip.
Each car has 3 feat slots max; exceeding -> `ERR FEAT_CAP`. Unknown feat -> `ERR BAD_FEAT`.
Success: `OK FEAT <id> <feat_name> slots=<used>`.

### UNDO
Revert the most recent timeline action (CAR / UPGRADE / RACE / FEAT). Undoing a CAR
removes the car and all of its race entries that were added by that CAR record.
Empty timeline -> `ERR NO_UNDO`. Success: `OK UNDO <action>` where action is the
reverted command name.

### LIST [class]
List registered cars sorted by id ascending. Optional class filter.
Format per line: `<id> <class> p=<power> g=<grip> w=<weight> lvl=<upgrade> slots=<feats>`
Then a final line `END LIST <count>`.

### RANK <k>
Top-k cars by best score across recorded race entries (cars with no entries excluded),
sorted by best score desc, then best time asc, then id asc.
`k` 1..50. Output per line: `<rank> <id> <score> <time>`, then `END RANK <count>`.

### STATS
Aggregate telemetry over all recorded race entries:
`STATS cars=<n> races=<m> best=<score> worst=<score> mean=<int> upgrades=<u> feats=<f>`
Mean is integer floor division of score sum by race count (0 when no races).
best/worst are 0 when no races.

## Errors (all exit 0)
`ERR BAD_CMD`, `ERR BAD_ARG`, `ERR BAD_ID`, `ERR BAD_CLASS`, `ERR BAD_ATTR`,
`ERR DUP_CAR`, `ERR NO_CAR`, `ERR CAP`, `ERR FEAT_CAP`, `ERR BAD_FEAT`,
`ERR NO_UNDO`, `ERR NO_RACE`.
