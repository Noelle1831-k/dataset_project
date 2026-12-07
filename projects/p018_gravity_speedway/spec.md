# Gravity Speedway — Deterministic Tick Race Simulator

Pure `stdin` -> `stdout` line protocol. Blank lines are ignored. `QUIT` or `EOF`
terminates with exit code `0`. Every malformed or out-of-domain request prints
`ERR <CODE>` and leaves state untouched (no crash, no non-zero exit).

## State

- `track_len` (1..100000), `base_energy` (1..100000) — set by `INIT`.
- vehicles keyed by unique id (1..16 chars, `[A-Za-z0-9_-]`).
- hazard sectors: `sector -> level` with `0 <= sector <= track_len`, `1 <= level <= 100`.
- `tick` — number of successfully applied `STEP` commands.
- undo stack (max 64 entries) of full state snapshots.

## Commands

### INIT <track_len> <energy>
Reset everything. `ERR NOINIT` is printed by any state command issued before a
successful `INIT`. Out-of-range values -> `ERR RANGE`.

Output: `OK INIT <track_len> <energy>`

### ADD <id> <accel> <handling> <mass>
`accel 1..100`, `handling 1..100`, `mass 1..100`. New vehicle starts at
`pos=0`, `speed=0`, `energy=base_energy`, `spins=0`, `status=READY`.
Duplicate id -> `ERR DUP`, malformed id -> `ERR ID`.

Output: `OK ADD <id> <energy>`

### STEP <id> <throttle> <steer> <boost>
`throttle 0..100`, `steer -100..100`, `boost 0..1`. Deterministic integer physics
on a non-finished vehicle:

```
eff   = accel + handling // 4
gain  = (throttle * eff) // 100
drag  = mass // 10 + speed // 40
next  = speed + gain - drag            (clamped at 0)
if handling < abs(steer):
      next = next - (abs(steer) // 25)  (clamped at 0)
cost  = 1 + throttle // 25 + abs(steer) // 50
```

If `energy < cost` -> `ERR ENERGY` (nothing changes). Otherwise `energy -= cost`;
then, when `boost == 1` and the remaining energy is at least 10,
`next += handling // 2 + 5` and `energy -= 10`. Finally
`speed = min(next, 5000)`, `pos = min(track_len, pos + 1 + speed // 100)`,
`tick += 1`, `total_steps += 1`, `status = RUNNING`. If `pos >= track_len`
then `status = FINISHED` and `finish_tick = tick`. A finished vehicle rejects
`STEP` with `ERR FINISHED`.

Output: `OK STEP <id> <pos> <speed> <energy> <status>`

### HAZARD <sector> <level>
Register/upgrade an obstacle sector; the stored level is the maximum of the old
and the new value. `ERR SECTOR` when the sector is outside `[0, track_len]`.

On every `STEP`, after the position update, if the vehicle lands on a hazard
sector (`sector = pos`) with level `L`:
`energy = max(0, energy - L)`, `speed = (speed * (100 - L)) // 100`,
`spins += 1`.

Output: `OK HAZARD <sector> <level> <hazard_count>`

### UNDO
Restore the snapshot recorded before the most recent mutating command
(`ADD`, `STEP`, `HAZARD`). Snapshot labels are the command names.
Empty stack -> `ERR UNDO`.

Output: `OK UNDO <label>`

### QUERY <id>
Output: `VEH <id> <pos> <speed> <energy> <accel> <handling> <mass> <spins> <status> <score>`

### LIST
Ids ascending, one row each. Output header `LIST <count>` then
`ROW <id> <pos> <speed> <status>`.

### RANK <k>
`k 1..1000`; ranks vehicles by `score desc`, then `pos desc`, then `id asc`
(lexicographic byte order). Only the first `k` rows are printed. No vehicles ->
`ERR EMPTY`.

Output: header `RANK <rows>` then `<rank> <id> <score> <pos> <speed>`.

### SCORE <id>
Output: `SCORE <id> <value>` where
`value = pos*100 + speed*10 + energy*2 - spins*50` and, when finished,
`value += track_len*50 + 5000 - finish_tick*10` (never below 0 overall).

### STATS
Output: `STATS <vehicles> <sum_pos> <mean_speed> <median_pos> <leader> <finished> <total_energy> <hazards> <ticks>`
Integer only: `mean_speed = sum_speed // vehicles` (0 when empty),
`median_pos` = lower median of ascending positions (0 when empty),
`leader` = `-` when empty else the id ranked first by the RANK ordering.

### TRACK
Output: `TRACK <track_len> <base_energy> <hazards> <vehicles> <ticks>`

### QUIT
Terminates with exit code `0`.

## Error codes

`ERR ARGS`, `ERR RANGE`, `ERR NOINIT`, `ERR DUP`, `ERR ID`, `ERR NOVEH`,
`ERR ENERGY`, `ERR FINISHED`, `ERR SECTOR`, `ERR EMPTY`, `ERR UNDO`, `ERR CMD`.
