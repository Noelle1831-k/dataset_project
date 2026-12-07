# Travel Planner — line protocol spec (Model-B)

Headless `stdin -> stdout` engine. One command per line, blank lines ignored,
`EOF` / `EXIT` / `QUIT` stop with exit code 0. Every malformed input prints one
`ERR <CODE>` line and keeps running with exit code 0.

## Cost / time model (integer cents, integer minutes)

`rate` cents-per-km: car 90, rail 55, bus 35, air 120.
`fee` cents: car 200, rail 300, bus 100, air 1500.
`pace` hundredths of a minute per km: car 120, rail 45, bus 160, air 15.
`fixed` minutes: car 10, rail 25, bus 15, air 90.

    base_cost = distance*rate + fee
    base_time = distance*pace // 100 + fixed

For `car` and `bus` only, the congestion percent is
`jam = (distance*7 + 11) % 25`, and

    cost = base_cost + base_cost*jam // 100
    time = base_time + base_time*jam // 100

All divisions are non-negative floor divisions.

## Score (0..1000)

    cost_term   = min(450, cost*450 // budget)   when budget > 0 else 0
    time_term   = min(300, time // 4)
    comfort_bp  = car 6000, rail 9000, bus 5000, air 7000
    comfort_term= (10000 - comfort_bp) // 40
    pref_term   = priority // 5 - 10
    score       = clamp(0, 1000, 1000 - cost_term - time_term - comfort_term + pref_term)
    over        = 1 when budget > 0 and cost > budget else 0

## Entities

Route fields: `id` (1..12 chars `[A-Za-z0-9_-]`), `from`/`to` (1..7 chars
`[A-Za-z][A-Za-z0-9]`), `mode` in {car,rail,bus,air}, `distance` 0..20000,
`budget` 0..10000000, `priority` 0..100. `budget=0` means "unbounded".

## Commands

| command | arguments | success output |
|---|---|---|
| `ROUTE` | `id from to mode distance budget [priority]` | `OK ROUTE id=<id> cost=<c> time=<t> score=<s> over=<0\|1>` |
| `UPDATE` | `id` + any of `from to mode distance budget priority` | `OK UPDATE id=<id> cost=<c> time=<t> score=<s> over=<0\|1>` |
| `REMOVE` | `id` | `OK REMOVE id=<id>` |
| `PLAN` | `from to [max_cost] [max_time] [n]` | `PLAN <count>` + `PICK <rank> id=.. mode=.. score=.. cost=.. time=.. over=..` |
| `FILTER` | `[from] [to] [mode] [max_cost] [max_time] [min_score] [n]` | `FILTER <count>` + `ITEM id=.. mode=.. cost=.. time=.. score=..` |
| `LEADERBOARD` | `[n] [mode] [from] [to]` | `LEADERBOARD <count>` + `RANK <i> id=.. score=.. cost=.. time=..` |
| `REPORT` | none | `REPORT ...` summary line + one `MODE <mode> count=.. mean_cost=..` per used mode |
| `ROLLBACK` | `[steps]` | `OK ROLLBACK steps=<k> restored=<count>` |

Ordering: `PLAN` and `LEADERBOARD` sort by `score` desc, `cost` asc, `time` asc,
`id` asc. `FILTER` sorts by `cost` asc, `time` asc, `id` asc. Default `n` is 10,
`n` must be 1..100. `PLAN` additionally requires `from` and `to` exact matches.

`REPORT` keys: `count`, `total_cost`, `mean_cost`, `median_cost`, `p90_cost`,
`min_cost`, `max_cost`, `over_budget`, `modes=<m1>:<n1>,<m2>:<n2>` (modes with
count > 0, in canonical mode order). Mean and median are floor integer divisions;
`p90` is nearest-rank: index `((count*9 + 9) // 10) - 1` clamped to `count-1`
on cost-sorted ascending values. `EMPTY REPORT` when no route exists.

## Errors

`ERR SYNTAX` (token/key shape, duplicate key, unknown command),
`ERR ARG` (non-integer, missing key, unknown key), `ERR RANGE` (bound violation
or bad mode), `ERR DUPLICATE` (id already registered), `ERR NOT_FOUND` (unknown id),
`ERR EMPTY` (no rollback history left / missing required plan argument).

## Journal

Every successful `ROUTE`, `UPDATE` and `REMOVE` pushes a snapshot of the whole
registry before the mutation. History keeps the newest 256 snapshots.
`ROLLBACK steps=k` restores the state captured before the k-th newest mutation
and discards those k entries; `k` is clamped to the available depth.
`ERR EMPTY` when no history exists.
