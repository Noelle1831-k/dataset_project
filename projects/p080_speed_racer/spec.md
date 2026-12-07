# Speed Racer — Deterministic Tick-Based Racing CLI

All state is integer. All geometry/physics use integer or scaled-integer math only.
stdin -> stdout, one command per line, blank lines ignored, `QUIT` or EOF exits 0.

## State
- `seedless` deterministic track table loaded at `INIT`.
- Cars: `id` (string, no spaces), `hp` (horsepower int 0..1200), `mass` (kg int 100..3000),
  `grip` (basis points 0..10000), `mode` (enum `S`/`T`/`M` = sprint/touring/multi), `tuned` (int ticks spent).
- Races: `rid` (int, increasing), `car`, `track` (name), `ticks` (int 1..600), `laps` (int >= 1).
- Weather table: global weather code `CLEAR|WET|STORM` plus a track-local override map.

## Physics (all integer, floors on non-negative values)
- `base_speed = (hp * 1000) // mass`
- `grip_speed = (base_speed * grip) // 10000`
- weather factor: CLEAR 10000, WET 7800, STORM 5200 (basis points)
- `eff_speed = (grip_speed * weather_factor) // 10000` for override weather, else global
- `tick_gain = (eff_speed * 3) // 10 + tuned * 7`
- `penalty` per tick: mode S adds 2, T adds 0, M adds 5 (M is multi-class, heavier)
- `net(tick) = tick_gain >= penalty ? tick_gain - penalty : 0`
- `race_distance = sum(net(tick)) over ticks`, laps multiply: `total = distance * laps`
- `avg_speed = total // ticks` when ticks > 0 else 0
- `score = (total * 1000) // (mass + 100)` -> integer score
- Track modifiers: `ALPINE` penalty +3 per tick, `COASTAL` grip -500, `URBAN` penalty +1.

## Commands
- `INIT "name"` — (re)initialize session, clears all cars/races/weather/history. Name must be a
  non-empty token. Response `OK <name>`.
- `ADD_CAR <id> <hp> <mass> <grip> <mode>` — validate ranges & uniqueness. `OK <id>`.
- `TUNE <id> <amount>` — amount 1..50, increments `tuned`, caps at 100 total. `OK <id> <tuned>`.
- `RACE <rid> <id> <track> <ticks> <laps>` — rid in 1..1000000000 and > any existing rid
  (strictly increasing),
  car must exist, track must be ALPINE|COASTAL|URBAN|PLAIN, ticks 1..600, laps 1..9.
  Response `OK <rid> <total>`.
- `WEATHER <code>` or `WEATHER <track> <code>` — set global or per-track. `OK <code>`.
- `UNDO` — undo the last state-changing command (ADD_CAR, TUNE, RACE, WEATHER). `OK <n>` where n is
  remaining undo depth. Fails `ERR EMPTY_HISTORY` when nothing to undo.
- `RANK` — list cars by score desc, then id lexicographically asc; emits a header
  `RANK <n>` followed by `RANK <pos> <id> <score>` rows. Only cars with at least one
  race count.
- `QUERY` — forms: `QUERY CARS`, `QUERY CAR <id>`, `QUERY RACES <id>`, `QUERY SCORE <id>`.
- `STATS` — `STATS` global summary; `STATS <id>` per-car.
- `QUIT` — exits 0.

## Errors
Any invalid input prints `ERR <CODE>` and state is unchanged. Codes: `SYNTAX`, `ARGS`,
`DOMAIN`, `NO_CAR`, `DUP_CAR`, `DUP_RACE`, `NO_RACE`, `BAD_TRACK`, `BAD_MODE`,
`EMPTY_HISTORY`, `NO_INIT`, `NO_DATA`.

## Output formats
- `QUERY CARS` -> `CARS <count>` then per car `CAR <id> <hp> <mass> <grip> <mode> <tuned>` sorted by id.
- `QUERY CAR <id>` -> `CAR <id> <hp> <mass> <grip> <mode> <tuned>`.
- `QUERY RACES <id>` -> `RACES <n>` then `RACE <rid> <track> <ticks> <laps> <total>` sorted by rid.
- `QUERY SCORE <id>` -> `SCORE <id> <score> <total>`; `NO_DATA` if never raced.
- `STATS` -> `STATS cars=<n> races=<n> total=<sum totals> avg=<sum//n> best=<best score>`
- `STATS <id>` -> `STATS <id> races=<n> total=<sum> avg=<sum//n> best=<best total>`

## Capacity bounds (identical in every language)
- At most 48 cars and 300 races; exceeding either yields `ERR DOMAIN`.
- The undo depth is capped at 400 snapshots (oldest snapshot is dropped first).
- Identifiers are 1..31 bytes; race ids are clamped to 1..1000000000 so that all four
  language ports use the same 64-bit-safe integer domain.
