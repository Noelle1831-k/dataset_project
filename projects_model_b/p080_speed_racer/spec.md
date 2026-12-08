# Speed Racer -- Model B CLI Contract

The engine reads one command per line from stdin and writes canonical lines to stdout.
Blank lines are ignored. `EXIT`, `QUIT`, or end-of-file terminates with status 0.
Every command is `VERB key=value ...`; keys are case-sensitive and values are canonical tokens.
All invalid input prints one `ERR <CODE>` line and keeps the process alive with exit status 0.
Codes: `SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `EMPTY`, `UNKNOWN`.

## Domain

Vehicles: `BOLT` (speed +8, accel +1, handling -2), `COMET` (+2, +6, +1),
`TITAN` (-2, +1, +9). Setups: `BALANCED` (0,0,0), `SLICK` (+4,+2,-2),
`GRIP` (-2,0,+6). Base speed, accel, and handling are integers in 1..100.
Effective stats are each bounded to 0..120 after vehicle and setup bonuses.
Racer IDs are 1..12 alphanumeric characters and are canonicalized to uppercase.

## Commands

- `REGISTER id=<id> vehicle=<vehicle> speed=<n> accel=<n> handling=<n>`
  Adds a racer with points 0, races 0, best_ms 0. Prints `OK REGISTERED <id> <vehicle>`.
- `TUNE id=<id> setup=<BALANCED|SLICK|GRIP>` Replaces the setup.
  Prints `OK TUNED <id> <setup>`.
- `RACE track=<STREET|RING|ALPINE> weather=<CLEAR|RAIN|FOG>`
  Scores every racer, ranks by ascending simulated time then racer id, updates points,
  races, and best_ms. Prints `RACE <track> <weather>`, one
  `RANK <place> <id> <time_ms> <gain>` per racer, then
  `SUMMARY racers=<n> winner=<id> best_ms=<n>`.
- `FILTER [vehicle=<vehicle>] [min_speed=<n>]` Prints `FILTER count=<n>`, then
  `ROW id=<id> vehicle=<vehicle> speed=<effective> accel=<effective> handling=<effective> points=<n>`
  for matching racers in id order.
- `LEADERBOARD top=<n>` with 1..20. Prints `LEADERBOARD top=<n> count=<n>`, then
  `LEAD rank=<n> id=<id> points=<n> races=<n> best_ms=<n>` in points desc,
  best_ms asc (unraced last), id asc order. `best_ms=0` means unraced.
- `REPORT id=<id>` Prints `PROFILE ...` plus `FIELD racers=<n> mean_points=<n>
  median_points=<n> p90_points=<n> outliers=<n>`; all rollups use integer division.
- `ROLLBACK steps=<n>` Undoes the last n state-changing commands (REGISTER, TUNE, RACE)
  using journal snapshots. Prints `OK ROLLBACK <n> restored=<id-count>`. Journal holds
  the latest 64 frames; n must be 1..min(steps available, 64).
- `EXIT` / `QUIT` terminates without output.

## Deterministic race arithmetic

Track weights and lengths: STREET (2,1,1, 2400 m), RING (1,1,2, 3000 m),
ALPINE (1,2,3, 3600 m). Ability = weighted effective stats. Weather penalties are
RAIN `(80-handling)*3` and FOG `(75-speed)*2`, floored at zero. Ability is floored at 1.
`time_ms = (length_m * 1000) // ability`. Race gain is `(n-place)*10 + 20` for the
winner and `(n-place)*10` otherwise. Ties are broken by racer id.
