# Speed Master — Time-Trial Racing CLI

Deterministic, line-oriented engine: stdin -> stdout. Blank lines ignored.
`QUIT` or EOF terminates with exit code 0. Every malformed request prints one
`ERR <CODE>` line and never aborts the session.

## Commands

### CAR <id> <top> <accel> <grip> <boosts>
Register a vehicle. `id` is 1..16 chars of `[A-Za-z0-9_]`.
`top` 50..500 (km/h scale), `accel` 10..200, `grip` 10..200, `boosts` 0..10.
Reply `OK CAR <id>`. Errors: `ERR ARGS`, `ERR RANGE`, `ERR DUP_ID`,
`ERR CAP` (more than 64 cars).

### TRACK <id> <length_m> <corners>
Register a circuit. `length_m` 100..10000, `corners` 1..20.
Reply `OK TRACK <id>`. Errors: `ERR ARGS`, `ERR RANGE`, `ERR DUP_ID`,
`ERR CAP` (more than 32 tracks).

### RUN <car_id> <track_id> <boost>
Simulate one lap. `boost` is 0 or 1; a boost consumes one unit of the car's
boost budget. Reply `LAP <car_id> <track_id> <lap_ms> <boosts_left>`.
Errors: `ERR ARGS`, `ERR NO_CAR`, `ERR NO_TRACK`, `ERR NO_BOOST`, `ERR CAP`
(more than 1024 recorded laps).

Lap model — pure integer arithmetic, `corners` equal segments
(the last segment absorbs `length_m % corners`):

```
seg_len = length_m / corners (+ remainder on the final segment)
cnr = (i * 37 + corners * 11) % 100 + 20        # 20..119 corner resistance
v   = top * (240 - cnr) / 240 + accel / 4 + grip * 3 / 10
if boost: v = v * 5 / 4                          # boost multiplier
seg_ms = seg_len * 3600 / v                      # floor division, v >= 1
lap_ms = sum(seg_ms)
```

### UNDO
Roll back the most recent successful state mutation (CAR, TRACK or RUN).
Reply `UNDO CAR <id>` / `UNDO TRACK <id>` / `UNDO RUN <car_id> <track_id>`.
`ERR EMPTY_HISTORY` when nothing is left to roll back.

### BEST <track_id>
Rank cars by their best lap on that circuit: ascending time, ties broken by
ascending car id, at most 5 rows.
```
BEST <track_id> <count>
R <rank> <car_id> <lap_ms>
```
`ERR NO_TRACK` for unknown circuits.

### QUERY <car_id>
```
CAR <id> top=<top> accel=<accel> grip=<grip> boosts=<b> laps=<n> best=<ms|->
```
`ERR NO_CAR` for unknown cars.

### STATS
```
STATS cars=<n> tracks=<n> laps=<n> mean=<ms|-> median=<ms|-> best=<ms|-> worst=<ms|->
```
Mean is floor of the integer average; median of an even count is the floor of
the two central values' average. Empty log prints `-` for every timing field.

### QUIT
Alias of EOF: exit 0.

## Error codes
`ERR ARGS`, `ERR UNKNOWN`, `ERR RANGE`, `ERR DUP_ID`, `ERR CAP`, `ERR NO_CAR`,
`ERR NO_TRACK`, `ERR NO_BOOST`, `ERR EMPTY_HISTORY`.
