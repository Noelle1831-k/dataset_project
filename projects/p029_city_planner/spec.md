# City Planner (p029) - deterministic CLI simulation

Pure stdin -> stdout line protocol. Blank lines are ignored, `QUIT` or EOF exits 0.
All money/score values are integers (no floating point anywhere).

## State
A city is a `W x H` grid (`1 <= W,H <= 80`) with a treasury, a tax rate in basis
points, a tick counter and a list of buildings (`id` starts at 1). Each cell holds
at most one building. Building types: `RES`, `COM`, `IND`, `PARK`, `ROAD`.

Base cost / per-tick upkeep per level: RES 1000/10, COM 1500/12, IND 2000/15,
PARK 500/5, ROAD 100/2. Levels are `1..5`; roads are always level 1.

## Reachability
Roads are seeds of a 4-neighbour BFS. Only empty cells are traversable, so other
buildings block movement. `DIST` of a road is 0; a building's `DIST` is
`1 + min(DIST)` over its passable neighbours, or `-1` when unreachable.
A building is `SERVED` when `0 <= DIST <= 4`.

## Commands
- `INIT W H BUDGET TAX` - reset city; `W,H` 1..80, `BUDGET` 0..5000000, `TAX` 0..10000 bps. -> `OK W H BUDGET TAX`
- `BUILD TYPE X Y [LEVEL]` - place a building, pay `cost*level`. -> `OK id cost budget`
- `UPGRADE ID` - raise level by one, pay `cost*(level+1)`. -> `OK id level cost budget`
- `DEMOLISH ID` - refund `cost*level/2`. -> `OK id refund budget`
- `STEP [N]` - advance 1..1000 ticks -> `TICK t POP p JOBS j EMP e HAP h REV r UPK u NET n BUDGET b`
- `UNDO` - restore the state before the last mutating command -> `OK UNDO tick buildings`
- `QUERY ID` - `B id TYPE x y Llevel DIST d SERVED s POP p JOBS j UPK u VAL v`
- `LIST TYPE` - `LIST TYPE count id1 id2 ...` (ids ascending)
- `RANK K` - `RANK k` then `#pos id TYPE VAL score` lines (score desc, id asc)
- `STATS` - one aggregate line (counts, population, jobs, happiness, revenue, score)
- `QUIT` - exit 0

## Tick model
Per building: RES pop = `8*level` served else `2*level`; COM jobs = `5*level` else
`1*level`; IND jobs = `7*level` else `2*level` and pollution `3*level`; PARK
happiness `4*level` else `1*level`. Totals feed:
`emp = min(pop, jobs)`, `unemp = 0 if pop==0 else (pop-emp)*10000//pop`,
`happy = clamp(50 + park - pollution - unemp//200, 0, 100)`,
`rev = pop*tax//1000`, `upkeep = sum(upkeep)`, `net = rev - upkeep`,
treasury `= max(0, treasury + net)`, `score = pop*3 + jobs*2 + happy*10 + treasury//10`.

## Errors
Every invalid command prints `ERR <CODE>` and exits 0. Codes: `ARGS`, `TYPE`,
`RANGE`, `LEVEL`, `OCCUPIED`, `BUDGET`, `NOENT`, `STATE`, `UNDO`, `CMD`, `CAP`.
Commands other than `INIT`/`QUIT` before a successful `INIT` yield `ERR STATE`.
