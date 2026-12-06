# Street Racers — Deterministic Turn-Based Race Engine

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All numbers are non-negative integers. Every invalid command prints `ERR <CODE>` and the
engine keeps running with the previous state intact.

## Commands

1. `INIT <track_len> <fuel> <heat_limit>` — reset the whole race. track_len 1..100000,
   fuel 0..100000, heat_limit 1..100000. Emits `OK INIT <track> <fuel> <heat_limit>`.
   Initialising again discards cars and history.
2. `ADD <id> <name> <speed> <handling> <nitro>` — register a car. id 1..100000 unique,
   name 1..16 chars `[A-Za-z0-9_]`, speed 1..100, handling 1..100, nitro 0..10, max 32
   cars. Emits `OK ADD <id>`. Inherits the INIT fuel value and starts at sector 0.
3. `MOVE <id> <delta> <boost>` — advance a car. delta 1..50, boost 0|1. Boost costs one
   nitro, adds `delta*3/2` sectors (floor) instead of `delta`, and raises more heat.
   Fuel cost equals the advanced sector count. A car that reaches track_len finishes and
   receives the next finish order. Heat above heat_limit makes the car BUSTED.
   Emits `OK MOVE <id> <pos> <heat> <fuel>`, then `FINISH <id> <order>` if it finished,
   then `BUSTED <id>` if it got busted.
4. `UNDO <k>` — roll back the last k mutating commands (INIT/ADD/MOVE). k 1..100.
   Emits `OK UNDO <k> <cars>`.
5. `RANK` — finished cars by finish order, then racing cars by position desc / heat asc /
   id asc, then busted cars by id asc. Emits `RANK <count>` and one
   `CAR <rank> <id> <name> <pos> <heat> <fuel> <STATUS>` line per car.
6. `QUERY <lo> <hi> [STATUS]` — sector range scan (0 <= lo <= hi <= track_len), optional
   STATUS in RACING|FINISHED|BUSTED|ANY. Emits `QUERY <count>` and `CAR <id> <name> <pos>
   <STATUS>` lines ordered by id ascending.
7. `EVAL <id>` — deterministic score:
   `pos*100 + speed*7 + handling*5 + nitro*30 - heat*3 - fuel - (busted ? 500 : 0)`.
   Emits `EVAL <id> <score>`.
8. `STATS` — `STATS cars=<n> active=<a> finished=<f> busted=<b> total_pos=<t>
   mean_pos=<m> median_pos=<md> top_pos=<x> nitro_used=<u> actions=<an>`.
   Mean and median are integer floor values; empty roster yields zeros.
9. `STATE` — `STATE track=<t> cars=<n> tick=<k> actions=<an> undo=<d> heat_limit=<h>`.

## Error codes

`ERR ARG` malformed/out-of-range arguments, `ERR STATE` command used before INIT,
`ERR DUPLICATE` repeated id, `ERR LIMIT` roster full, `ERR NOTFOUND` unknown id,
`ERR BUSTED` / `ERR FINISHED` illegal move on a spent car, `ERR NITRO` boost without
nitro, `ERR FUEL` not enough fuel, `ERR RANGE` bad query range, `ERR CMD` unknown command.

## Undo semantics

A full snapshot of the race (cars, occupancy, tick, finish counter, action count, nitro
used) is pushed before every successful mutation. `UNDO k` pops up to k snapshots
(never below the initial state) and restores it wholesale.
