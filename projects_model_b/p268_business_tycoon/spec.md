# Business Tycoon — deterministic CLI specification

All input is line-oriented stdin. Empty lines are ignored. Commands and values are canonical tokens; keys are lower-case `key=value` fields. Successful actions print one or more `OK`/report lines. Invalid syntax, state, or arguments print exactly `ERR <CODE>` and processing continues. `EXIT` and `QUIT` terminate with status 0.

## State

- `capital`, `turn`, cumulative `revenue`, cumulative `cost`, and a staff registry.
- Staff fields: unique `id`, `role` in `ENG|SALES|OPS`, integer `skill` 0..100, integer `salary` 0..100000.
- At most 96 staff. History keeps at most 512 state snapshots.

## Commands

1. `INIT capital=<0..1000000000>` — reset the company and clear history. Output `OK INIT capital=C turn=0 staff=0`.
2. `HIRE id=<token> role=<ROLE> skill=<0..100> salary=<0..100000>` — staff cap 96; duplicate ids are `ERR EXISTS`. Output `OK HIRED id=... role=... skill=... salary=... staff=N`.
3. `UPDATE id=<token> [skill=<0..100>] [salary=<0..100000>]` — at least one field; output `OK UPDATED id=... skill=... salary=... staff=N`.
4. `REMOVE id=<token>` — output `OK REMOVED id=... staff=N`.
5. `STEP demand=<0..100000> price=<0..10000> marketing=<0..1000000>` — advance one turn. Output `OK STEP turn=T sold=S revenue=R cost=C capital=K`, followed by zero or more alert lines (`ALERT NO_STAFF`, `ALERT LOW_CAPITAL`, `ALERT CAPACITY_LIMIT`).
6. `ROLLBACK steps=<1..512>` — restore the state before the last N mutations and discard those snapshots. If history is empty: `ERR EMPTY`; if N exceeds history: `ERR RANGE`. Output `OK ROLLBACK steps=N turn=T capital=K staff=S`.
7. `REPORT [role=<ROLE>] [sort=skill|salary|id] [top=<1..20>]` — output `REPORT ...`, `METRICS ...`, optional `FILTER ...`, ranked `EMP ...` lines, or `EMPTY`.

## Simulation formula (non-negative integer arithmetic)

`capacity = 30 + 2*sum(skill of ENG) + 3*sum(skill of OPS) + 4*sum(skill of SALES)`.
`reach = demand + marketing // 25`; `sold = min(reach, capacity)`; if `price > 50`, `sold = sold * 50 // price`.
`revenue = sold * price`; `cost = sum(salary) + marketing`; `capital += revenue - cost`; `turn += 1`.
Metrics use integer floor: `mean_skill = sum(skill)//count`; median salary is the lower middle for even counts after sorting.

Sorting is descending for `skill` and `salary`, then deterministic id ascending; `id` sort is ascending. Defaults: `sort=skill`, `top=20`.

## Error codes

`UNKNOWN`, `ARG`, `TYPE`, `RANGE`, `UNINIT`, `NOT_FOUND`, `EXISTS`, `LIMIT`, `EMPTY`.
