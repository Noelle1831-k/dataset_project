# Strategic Planning Simulator (Model-B)

A deterministic, line-oriented strategy planning engine. Every command reads one
line from stdin and writes zero or more lines to stdout. Blank lines are ignored.
`EXIT`, `QUIT`, or EOF terminates with status 0. Invalid input prints `ERR CODE`
and never terminates the session.

## Commands

- `INIT name=<token> budget=<int> target=<int>` starts a scenario exactly once.
  budget is `0..1000000`, target is `1..1000`.
- `REGISTER id=<token> sector=<civil|defense|research|infra> priority=<1..5> cost=<int>`
  adds a plan. IDs are unique, cost is `1..100000`.
- `ACT id=<token> amount=<int>` invests budget into an active plan. The effective
  progress is `max(1, amount * sector_mult / 10000)`, capped by the remaining cost.
- `UNDO [steps=<int>]` rolls back the most recent successful ACT transactions.
  steps defaults to 1, must be `1..1000` and no larger than the journal.
- `EVAL [id=<token>]` computes ratio basis points, score, grade and aggregate
  mean/median. Sorted score output is deterministic.
- `QUERY [sector=<s>] [min_score=<int>] [sort=<score|progress|id>] [top=<int>]`
  filters and ranks plans. Defaults: min_score=0, sort=score, top=100.
- `STATE` prints scenario counters followed by plans in ID order.

## Integer Model

Sector weights: civil=0, defense=3, research=2, infra=1.
Sector multipliers: civil=9500, defense=11000, research=10500, infra=9000.
`ratio_bp = progress * 10000 / cost` (floor). `score = ratio_bp * (12 + priority *
3 + sector_weight) / 100` (floor). Grades: A >= 2200, B >= 1600, C >= 1000,
D >= 500, otherwise F. All arithmetic is non-negative integer arithmetic.

## Error Codes

`SYNTAX`, `ARG`, `RANGE`, `UNKNOWN`, `STATE`, `CONFLICT`, `NOT_FOUND`, `BUDGET`,
`UNDO`. Errors are followed by a valid command in recovery tests.
