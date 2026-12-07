# Turbo Rally -- CLI engine specification

Pure stdin -> stdout line protocol. Every command prints one or more lines and the
process always exits with code 0. Blank lines are ignored. `QUIT` or EOF ends the
session. All arithmetic is exact integer arithmetic on non-negative operands.

## Stage model

A session holds one stage (`surface`, `weather`, `length` metres) and up to 48
vehicles. One segment covers 100 m, so `segments_cap = length // 100` (>= 1).

Surface codes: `tarmac`=0, `gravel`=1, `snow`=2.
Weather codes: `dry`=0, `wet`=1, `storm`=2.
Tyre codes: `soft`=0, `medium`=1, `hard`=2.
Status codes: ready=0, racing=1, finished=2, retired=3.

Grip tables (surface, weather, tyre):

- grip base: tarmac 95, gravel 78, snow 65
- weather penalty: dry 0, wet 8, storm 18
- tyre bonus: soft +6, medium 0, hard -5
- `grip = clamp(base - penalty + bonus, 20, 100)`

Speed percentages: surface (100, 92, 80), weather (100, 90, 78),
tyre (104, 100, 96).

## Commands

### `INIT <surface> <weather> <length>`
Validates the stage, resets the garage and prints `OK INIT <surface> <weather> <length>`.
`length` must be in [100, 100000]. Errors: `ERR ARGS`, `ERR SURFACE`, `ERR WEATHER`, `ERR RANGE`.

### `ADD <vid> <name> <power> <mass> <tire>`
`vid` matches `[A-Za-z0-9_]{1,16}`, `name` matches `[A-Za-z0-9_]{1,20}`,
`power` in [50, 900], `mass` in [500, 2500]. Prints `OK ADD <vid>`.
Errors: `ERR ARGS`, `ERR ID`, `ERR NUM`, `ERR RANGE`, `ERR TIRE`, `ERR STATE`
(no stage yet), `ERR DUP`, `ERR FULL`.

### `DEL <vid>`
Removes a vehicle, prints `OK DEL <vid>`. Errors: `ERR ARGS`, `ERR NOENT`.

### `RUN <vid> <throttle> <segments>`
`throttle` in [0, 100], `segments` in [1, 20]. Requires a stage and enough
remaining segments. Per segment:

```
v_base = max(1, (power * 100) // mass)
speed  = (v_base * surf_pct * wx_pct * tire_pct * eff_throttle * vary) // 10000000000
dt     = 100000 // max(1, speed)
wheelspin = max(0, throttle - grip)
dmg    = wheelspin // 8
```

`vary` is `100 - (r0 % 11)` where the deterministic LCG
`next(s) = (s * 16807 + 11) % 2147483647` is seeded from the vehicle id hash,
the stage, and the segment number. A hazard roll `r1 % 100 < hazard_pct` adds
`200 + (r2 % 1301)` ms and `5 + (r3 % 15)` damage points, where
`hazard_pct = surface_hazard + weather_hazard` (8/18/25 and 0/5/12).
Damage at or above 100 retires the vehicle and stops the run.

Prints `OK RUN <vid> <segs_run> <delta_ms> <damage> <total_ms>` and then either
`RETIRE <vid> <total_ms>` or `FINISH <vid> <total_ms>` when the stage is complete.
Errors: `ERR ARGS`, `ERR STATE`, `ERR NOENT`, `ERR NUM`, `ERR RANGE`,
`ERR RETIRED`, `ERR FINISHED`.

### `UNDO [steps]`
Rolls back the last `steps` (default 1) mutating commands, prints `OK UNDO <n>`.
Errors: `ERR ARGS`, `ERR NUM`, `ERR RANGE`, `ERR EMPTY`.

### `QUERY <vid>`
Prints `VEH <vid> <name> <power> <mass> <tire> <damage> <done> <total_ms> <status>`.
Errors: `ERR ARGS`, `ERR NOENT`.

### `RANK [k]`
Sorts finished (time asc, id asc), racing (done desc, time asc, id asc),
ready (id asc), retired (done desc, id asc). Prints `RANK <shown>` followed by
`<pos> <vid> <status> <total_ms> <damage>` lines. Errors: `ERR ARGS`, `ERR NUM`, `ERR RANGE`.

### `STATS`
Prints `STATS <n> <finished> <retired> <total_damage>`; when at least one vehicle
finished, also `TIMES <mean> <median> <best> <worst>` (integer floor mean and
lower median) and `BEST <vid>`.

Unknown command: `ERR CMD`. Invalid integer: `ERR NUM`.
