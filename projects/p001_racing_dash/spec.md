# Racing Dash — Deterministic Tick-Based Racing CLI

Pure stdin -> stdout line protocol. Blank lines ignored. `EOF`/`QUIT` exits 0.
All arithmetic integer-only. Errors print `ERR <CODE>` on stdout and exit code stays 0.

## Model
A race has a track length `L` (metres), a tick counter `t`, and a roster of cars.
Each car has: `id` (string, unique), `name`, `speed` (base metres per tick), `boost`
(extra metres consumed once per tick when `NOS` active), `nos` (remaining nitro units),
`pos` (metres travelled), `lane` (0..2), `status` (`RUNNING` | `FINISHED` | `CRASHED`),
`traffic_hits`, `ticks`.

Movement per STEP: `advance = speed + (nos > 0 ? boost : 0)`. If `nos > 0` then one
nitro unit is spent. Advance is added to `pos`. If `pos >= L` the car becomes
`FINISHED`, and `pos` is clamped to `L`. `ticks` increments for every running car
each step. Cars already finished/crashed do not move.

Traffic: `TRAFFIC <lane> <density>` injects `density` traffic blocks into that lane
(0..2), each block occupying the lane at the current tick. A car in that lane with
`density >= 2` crashes (status `CRASHED`) and gains `traffic_hits += density`.
Cars that crash keep their `pos`.

Ranking (STANDINGS): finished cars first ordered by `ticks` ascending then `id`
ascending; then running cars by `pos` descending then `id` ascending; then crashed
cars by `pos` descending then `id` ascending.

## Commands
- `INIT <length>` — reset world; length 1..100000. Prints `OK INIT <length>`.
- `ADD_CAR <id> <speed> <boost> <nos> <lane>` — speed 1..999, boost 0..999, nos 0..999, lane 0..2. Prints `OK ADD_CAR <id>`.
- `STEP <n>` — advance n ticks (1..1000). Prints `OK STEP <n> <moved_total>` where moved_total is the sum of pos deltas over all cars.
- `TRAFFIC <lane> <density>` — lane 0..2, density 1..9. Prints `OK TRAFFIC <lane> <crashed_count>`.
- `STANDINGS` — prints `STANDINGS <count>` then one `ROW <rank> <id> <status> <pos> <ticks>` line per car.
- `UNDO` — reverts the most recent state-changing command (INIT/ADD_CAR/STEP/TRAFFIC/BOOST). Prints `OK UNDO <label>` or `ERR NO_UNDO`.
- `BOOST <id> <amount>` — add `amount` (1..999) nitro units to a car. Prints `OK BOOST <id> <nos>`.
- `STATE <id>` — prints `STATE <id> <status> <pos> <lane> <ticks> <traffic_hits> <nos>` or `ERR NO_CAR`.
- `STATS` — prints `STATS cars=<n> running=<n> finished=<n> crashed=<n> total_pos=<n> lead=<id|-> avg_pos=<n> best_ticks=<n|->`.
- `QUIT` — exit 0.

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP_ID`, `ERR NO_CAR`, `ERR NO_RACE`,
`ERR NO_UNDO`, `ERR UNKNOWN`.
