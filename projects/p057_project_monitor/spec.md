# Project Monitor — deterministic CLI spec

Pure stdin -> stdout line protocol. Blank lines are ignored. A line of `QUIT` or EOF
terminates with exit code 0. Every validation failure prints `ERR <CODE>` (exit code 0)
and leaves all state untouched.

## Commands

| Command | Arguments | Meaning |
| --- | --- | --- |
| `INIT` | `<org_budget>` (0..1e9) | Reset engine: tick=0, no projects, budget cap. |
| `ADD` | `<id> <cost> <deadline> <priority>` | Create project. cost 1..1e6, deadline 1..100000, priority 1..5, id alnum/underscore len<=16. |
| `ALLOC` | `<id> <units>` | Set resource units 0..100 for a live project. |
| `TICK` | `<k>` | Advance k ticks (1..10000) applying per-tick progress/spend. |
| `DROP` | `<id>` | Delete project and refund its cost to the budget pool. |
| `UNDO` | none | Restore the state snapshot taken before the last mutating command. |
| `RANK` | `<k>` | Print top-k projects by efficiency score, tie-break progress desc then id asc. |
| `STATS` | none | Print aggregate portfolio statistics on one line. |
| `STATE` | `<id>` | Print the full record of one project. |

## Simulation rules (integer only)

* `PROGRESS_GAIN = units * 3` per tick, capped at `PROGRESS_MAX = 1000` (permille).
* `SPEND_GAIN = units * 2` per tick, capped at the project `cost`.
* A project is `DONE` when progress reaches 1000; `DONE` projects stop accruing.
* A live project is `LATE` when `tick > deadline` and progress < 1000, else `ACTIVE`.
* Budget gate: sum of live project costs must stay `<= org_budget` on `ADD`.
* `score = (progress * priority) // 5`, `+400` when `DONE`, `-400` when `LATE`, floored at 0.
* `avg_progress = sum(progress) // live_projects` (0 when the portfolio is empty).
* History keeps up to 256 whole-state snapshots (oldest discarded first).

## Output shapes

* `OK INIT budget=<b> tick=0`
* `OK ADD <id> cost=<c> deadline=<d> priority=<p>`
* `OK ALLOC <id> units=<u>`
* `OK TICK tick=<t>`
* `OK DROP <id> refund=<c>`
* `OK UNDO tick=<t> projects=<n>`
* `RANK <k> count=<n>` followed by `<pos> <id> score=<s> progress=<p> status=<st>`
* `STATS projects=<n> active=<a> done=<d> late=<l> avg_progress=<x> total_spent=<s> budget_left=<b>`
* `STATE <id> cost=<c> deadline=<d> priority=<p> units=<u> progress=<p> spent=<s> status=<st>`

## Error codes

`ERR ARG`, `ERR STATE`, `ERR ID`, `ERR DUP`, `ERR BUDGET`, `ERR NOENT`, `ERR LOCKED`,
`ERR EMPTY`, `ERR CMD`, `ERR RANGE`.
