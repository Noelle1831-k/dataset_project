# Turbo Drift CLI Specification

Pure stdin/stdout simulator. Ignore blank lines. `QUIT` or EOF exits 0. Invalid input prints one `ERR <CODE>` line and keeps running.

State: session (`track`, `grip`, `pos`, `score`, `combo`, `tire`, `seq`), car registry (id, power, grip, best, runs), drift events, and an undo snapshot stack.

## Commands
- `INIT <track 10..10000> <grip 1..100>` reset the whole session and registry. `OK INIT track=<n> grip=<n>`
- `CAR <id> <power 1..1000> <car_grip 1..100>` create or update a car. `CAR <id>` removes a non-active car. IDs are 1..8 ASCII alphanumerics. Output `OK CAR id=<id> power=<p> grip=<g> mode=add|update` or `OK CAR id=<id> mode=remove`.
- `SELECT <id>` choose the active car. `OK SELECT id=<id> pos=<n>`
- `DRIFT <speed 1..300> <angle 1..90> <ticks 1..20>` run a drift. Movement is `((speed+10)*ticks)//20`, at least `ticks`; it must fit the track. Score is accumulated per tick with angle, speed, car grip and track grip, a combo bonus, and a tire penalty at wear >=80. Reaching the track end adds a 500-point finish bonus. Output `OK DRIFT seq=<n> car=<id> gain=<n> pos=<n> score=<n> combo=<n> tire=<n>`.
- `UNDO <n 1..100>` restore the last `n` drift snapshots. `OK UNDO n=<n> seq=<n> pos=<n> score=<n>`
- `QUERY <lo> <hi>` list events with seq in the inclusive range, then `QUERY count=<n> sum=<n> max=<n>`. Each event: `EVT seq=<n> car=<id> speed=<n> angle=<n> ticks=<n> gain=<n> end=<n>`.
- `STATS` print `STATS events=<n> total=<n> best=<n> mean=<n> median=<n> pos=<n> track=<n> tire=<n> active=<id|->` and the top three cars by best descending, then id ascending: `TOP rank=<n> id=<id> best=<n> runs=<n>`.

Error codes include `NO_INIT`, `SYNTAX`, `ARG`, `UNKNOWN_CMD`, `NO_CAR`, `CAR_ACTIVE`, `TRACK_END`, `UNDO`, `RANGE`, `LIMIT`. Arithmetic is integer floor on non-negative values; every command exits 0.
