# City Traffic Manager — deterministic tick simulation CLI

Pure stdin -> stdout line protocol. Blank lines are ignored, every command is
one line, tokens are separated by spaces. `QUIT` or EOF terminates with exit
0. Every malformed or illegal command prints exactly one `ERR <CODE>` line and
processing continues; the process never crashes.

## Commands

| # | Command | Meaning |
|---|---------|---------|
| 1 | `INIT <budget>` | Initialise the city with an integer budget (0..1e9). Only legal once; a second INIT is `ERR STATE`. |
| 2 | `ADD <id> <src> <dst> <cap> <demand> <cost>` | Build a directed road. Debits `cost` from the budget. |
| 3 | `DROP <id>` | Demolish a road, refunding `cost/2` (integer floor). |
| 4 | `SIGNAL <node> <green> <cycle>` | Install/update a signal: `green` ticks open out of every `cycle`. |
| 5 | `STEP <n>` | Advance the simulation `n` ticks (1..1000). |
| 6 | `UNDO` | Roll back the most recent ADD / DROP / SIGNAL / STEP. |
| 7 | `QUERY <id>` | Show one road and its live counters. |
| 8 | `RANK <k>` | Top-`k` roads by queue length (ties: ascending id). |
| 9 | `STATS` | Aggregate report: service ratio, mean/median queue and letter grade. |

## Grammar and numeric rules

* Tokens: ASCII, no quoting. A *name* is 1..32 chars of `A-Z a-z 0-9 _ -`.
* Integers are strictly `[-]digits` (no `+`, no `.`, no exponent, length <= 12). Each field has a closed range; out-of-range is `ERR ARG`.
* All simulation counters are non-negative integers; every division is floor division of non-negative values.

## Road model

A road is `(id, src, dst, cap, demand, cost)` plus live state `queue`, `flow`,
`moved`. `src != dst` is required, ids are unique, `cap` in `1..100000`,
`demand` in `0..100000`, `cost` in `0..1000000000`.

## Tick semantics

`tick` starts at 0; `STEP n` runs `n` iterations, each first incrementing `tick`,
then for every road (in insertion order):

```
signal  = signal installed on road.src (absent => permanently green)
opened  = (tick % cycle) < green          when a signal exists
arrive  = demand
avail   = queue + arrive
flow    = opened ? min(cap, avail) : 0
queue   = avail - flow
moved  += flow
city.arrived += arrive ; city.moved += flow ; city.delay += queue (after update)
peak = max(peak, sum of queues)
```

`STEP` prints `STEP <tick> <moved_in_this_command> <total_queued>`.
A command that would move nothing still advances ticks.

## Undo model

Each mutating command pushes one inverse action:
ADD -> remove road and refund cost; DROP -> re-insert the road at its old
index and take back the refund; SIGNAL -> restore the previous timing (or delete
it when newly created); STEP -> restore every road queue/flow/moved plus
tick, arrived, moved, delay and peak. `UNDO` itself is not recorded, an empty
stack is `ERR UNDO`.

## Output formats

```
INIT   -> OK <budget>
ADD    -> OK <id> <remaining_budget>
DROP   -> OK <id> <refund> <remaining_budget>
SIGNAL -> OK <node> <green> <cycle>
STEP   -> STEP <tick> <moved_this_cmd> <total_queued>
UNDO   -> UNDO <ADD|DROP|SIGNAL|STEP>
QUERY  -> ROAD <id> <src> <dst> <cap> <demand> <cost> <queue> <flow> <moved>
RANK   -> RANK <shown>            then per road  <pos> <id> <queue> <flow> <congestion_bp>
STATS  -> STATS <tick> <roads> <arrived> <moved> <delay> <queued> <peak> <mean> <median> <service_bp> <grade>
```

`congestion_bp = queue * 10000 / cap` (floor). `service_bp = moved*10000/arrived`
(floor, `10000` when nothing arrived). Letters: `>=9500 A`, `>=8500 B`, `>=7000 C`,
`>=5000 D`, otherwise `F`. `mean = queued / roads` (0 when no roads);
`median` = middle of the sorted queue list, for an even count `(a+b)/2` floor.

## Error codes

`ERR SYNTAX` (unknown verb / missing INIT), `ERR ARG` (arity, name or integer
violation, `src == dst`, `green > cycle`), `ERR DUP` (road id exists),
`ERR BUDGET` (cost exceeds budget), `ERR NOENT` (QUERY/DROP unknown id),
`ERR RANGE` (STEP/RANK out of 1..1000), `ERR UNDO` (empty undo stack),
`ERR STATE` (INIT repeated).
