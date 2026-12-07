# Office Workload Balancer (Model-B)

Line protocol: one command per line; blank lines are ignored; `EXIT` or `QUIT` stops with status 0.
Every successful mutation prints `OK ...`; every rejected input prints `ERR <CODE>` and keeps the process alive.

## Commands
- `REGISTER emp=<id> name=<word> capacity=<1..1000> skill=<1..100>` creates an employee.
- `ASSIGN task=<id> emp=<id> effort=<1..1000> priority=<1..5>` creates an open task; total open effort per employee may not exceed capacity.
- `UPDATE emp=<id> capacity=<1..1000>` changes capacity; `UPDATE task=<id> status=<OPEN|DONE>` changes task state.
- `REMOVE emp=<id>` removes an employee and their tasks; `REMOVE task=<id>` removes one task.
- `FILTER [capacity_min=<n>] [skill_min=<n>] [load_max=<n>]` lists employees by ascending id.
- `LEADERBOARD top=<1..100> metric=<load|util|score>` prints a summary and ranked employees.
- `ROLLBACK steps=<1..1000>` restores the state before that many mutations.

## Exact arithmetic
Load is open effort. Utilization is `load * 10000 // capacity`. Balance score is
`skill * 100 + (10000 - abs(util - 5000)) // 2`. Rankings descend by metric and
break ties by ascending employee id. Rollup mean, median and p90 use integer floor
arithmetic over ascending loads. All invalid commands produce `ERR SYNTAX`,
`ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR OVERLOAD`, or `ERR EMPTY`.
