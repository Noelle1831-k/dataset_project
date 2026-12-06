# Breakneck Racer — Deterministic Tick Racing Engine

## Purpose
Turn/tick-based racing simulation. All state is integer. Every command is one line
on stdin, output is one line on stdout. EOF and `QUIT` exit with code 0. Blank
lines are ignored. Any invalid input prints `ERR <CODE>` and leaves state intact.

## State model
- Cars: `id` (string token), `speed` (0..400 km/h nominal), `accel` (0..100),
  `handling` (0..100), `mass` (100..2000 kg), `owner` (string token).
- Tracks: `id`, `length` (1..100000 m), `grip` (0..100 basis points), `corners`
  (0..200 count of sharp turns).
- Races: `id`, `track`, ordered list of car ids, current tick index, per-car
  progress (metres, integer), per-car damage (0..100), per-car finished flag.
- History: a LIFO stack of full snapshots, capacity 64, used by `UNDO`.

## Commands
1. `INIT <seedless_capacity>` — reset all state; capacity in 8..512. Prints `OK INIT`.
2. `CAR <id> <speed> <accel> <handling> <mass> <owner>` — create or replace a car.
   Prints `OK CAR <id>`. Errors: `ERR ARG`, `ERR RANGE`, `ERR ID`.
3. `TRACK <id> <length> <grip> <corners>` — create or replace a track. Prints
   `OK TRACK <id>`. Errors: `ERR ARG`, `ERR RANGE`, `ERR ID`.
4. `RACE <race_id> <track_id> <n> <car1> ... <carN>` — start a race, all cars at
   progress 0. Requires 1 <= n <= 8, distinct car ids, all registered, and the
   track to exist. Prints `OK RACE <race_id> <n>`. Errors: `ERR ARG`,
   `ERR NOENT`, `ERR DUP`, `ERR CAP`.
5. `TICK <race_id> <k>` — advance k ticks (1..50). Deterministic physics:
   - effective speed = speed + accel*3 + handling/4, then reduced by corner
     penalty `corners * (100 - handling) / 20` per tick squared growth applied
     once, and by damage: `eff = eff - damage * 4`.
   - grip bonus: `eff += eff * grip / 20000` (integer floor, non-negative).
   - damage gain per tick = `max(0, corners * (300 - handling) / 400 - 1)` and
     extra `+2` when eff exceeds 320.
   - progress increases by `max(0, eff)` metres, capped at track length; the
     first car to reach length sets `finished` and stops gaining progress.
   Prints `OK TICK <race_id> <tick_index> <leader> <leader_progress>` where
   leader is the leading car id, ties broken by lexicographically smallest id.
   Errors: `ERR ARG`, `ERR NOENT`, `ERR STATE`.
6. `UNDO <n>` — roll back the last n mutating commands (1..32). Prints
   `OK UNDO <n_actually_rolled_back>`. Errors: `ERR ARG`, `ERR STATE`.
7. `QUERY <kind> ...` — read-only listings:
   - `QUERY CARS` -> `CARS <count> [id:speed:handling ...]` sorted by id.
   - `QUERY TRACKS` -> `TRACKS <count> [id:length:grip ...]` sorted by id.
   - `QUERY RACE <race_id>` -> `RACE <id> <tick> <track> <n> [car:progress:damage:flag ...]`
   - `QUERY LEADER <race_id>` -> `LEADER <car> <progress>` (or `ERR STATE`).
   - `QUERY BEST <race_id> <k>` -> `BEST <k> [car:progress ...]` top-k by
     progress desc, then damage asc, then id asc.
   Errors: `ERR ARG`, `ERR NOENT`.
8. `STATS <race_id>` — aggregates: `STATS <race_id> <total_progress> <mean>
   <median> <max> <min> <damaged_count> <finished_count>` using integer floor
   mean and lower/upper median average with floor semantics.
   Errors: `ERR ARG`, `ERR NOENT`.
9. `QUIT` — exit 0.

## Error codes
`ERR ARG` token count / numeric parse / unknown subcommand.
`ERR RANGE` numeric value outside documented bound.
`ERR ID` malformed identifier (must be 1..24 chars of alnum, `_`, `-`).
`ERR NOENT` referenced entity missing.
`ERR DUP` duplicate car in a race field.
`ERR CAP` capacity exceeded (cars, tracks, races, history full).
`ERR STATE` command not legal in current state.

## Determinism
No clocks, no RNG, no file I/O. Integer arithmetic only; all divisions are
floor division on non-negative numerators so Python `//`, JS `Math.floor`,
C/C++ integer division agree exactly.
