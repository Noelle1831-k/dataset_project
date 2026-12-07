# Turbo Drift Extreme — CLI Engine Spec

Deterministic stdin->stdout line protocol. EOF or `QUIT` exits 0. Blank lines ignored.

## State
- Session: initialized flag, tick counter, cars[], history stack.
- Car: numeric id (int >= 1), name (token, no spaces), grip (1..100), power (1..100),
  score (int), combo (int >= 0), state ("READY" | "DRIFT" | "SPIN" | "OUT"), last_drift_tick.
- Capacity: max 32 cars.

## Commands (one per line, whitespace separated)
1. `INIT <seed_grip> <seed_power>` — reset world. Valid 1..100 ints. Re-INIT clears all.
   Output: `OK INIT`
2. `ADD_CAR <id> <name> <grip> <power>` — create car in READY state, score 0, combo 0.
   Errors: `ERR DUP_ID`, `ERR BAD_ARGS`, `ERR CAPACITY`, `ERR NO_INIT`.
   Output: `OK ADD <id>`
3. `DRIFT <id> <tier> <quality>` — execute a drift. tier 1..4, quality 1..100.
   score_gain = tier * quality * (grip + power) // 100, doubled when combo >= 3
   (combo read before the increment). A quality >= 90 clean line adds tier * 5 bonus.
   combo increments; quality < 20 => state SPIN (score_gain halved, combo resets 0).
   Both SPIN and DRIFT set the drift attempt counter; SPIN also bumps the spin counter.
   Records history entry with inverse (delta score, delta combo, prior state).
   Output: `OK DRIFT <id> <gain> <combo>` or `ERR NO_CAR`, `ERR BAD_ARGS`, `ERR SPUN`.
4. `STEP <n>` — advance n ticks (1..1000). Each tick: combo decays by 1 (floor 0) for
   non-SPIN cars; cars with combo 0 and state DRIFT fall back to READY.
   A car in SPIN recovers to READY on the next tick (one tick of recovery).
   Output: `OK STEP <tick>`
5. `UNDO <k>` — roll back k mutations (1..history size). Output: `OK UNDO <k>`
   or `ERR UNDO_EMPTY`, `ERR BAD_ARGS`.
6. `QUERY <id>` — Output `CAR <id> <name> <grip> <power> <score> <combo> <state>`
   or `ERR NO_CAR`.
7. `QUERY ALL` — list cars sorted by id ascending, one `CAR ...` line each, then `END <count>`.
8. `RANK [top]` — top K (default 3, 1..32) by score desc, then combo desc, then id asc.
   Output `RANK <pos> <id> <name> <score>` lines then `END <count>`.
9. `STATS` — `STATS <cars> <total_score> <avg_score> <max_score> <drift_count> <spun_count>`
   avg_score = total_score // cars (0 if none). Also `BEST <id> <name> <score>` or `BEST NONE`.
10. `QUIT` — exit 0.

## Errors
All invalid input prints `ERR <CODE>` on stdout and exit code stays 0. Codes:
`ERR BAD_ARGS`, `ERR NO_INIT`, `ERR DUP_ID`, `ERR NO_CAR`, `ERR CAPACITY`,
`ERR UNDO_EMPTY`, `ERR UNKNOWN`, `ERR SPUN`.

## Determinism
Integer arithmetic only. No RNG, no clock, no floats on output.
