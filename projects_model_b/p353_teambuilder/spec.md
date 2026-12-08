# TeamBuilder Model-B Specification

TeamBuilder is a deterministic, turn-based sports management simulator. It reads
canonical `COMMAND key=value ...` lines from stdin and writes one or more result
lines to stdout. Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminate with
status 0. Invalid commands return `ERR <CODE>` and never mutate state.

## Commands

- `REGISTER team=<id> name=<name> budget=<0..1000000>` creates a team.
- `RECRUIT team=<id> athlete=<id> role=<guard|wing|post> skill=<0..100> stamina=<0..100> salary=<0..100000>` signs an athlete; the salary is deducted from budget.
- `TRAIN team=<id> athlete=<id> drill=<offense|defense|condition>` spends 10 credits and applies capped stat changes.
- `MATCH home=<id> away=<id>` simulates one deterministic fixture between teams with at least three athletes.
- `FILTER [team=<id>] [role=<role>] [min_skill=<0..100>] [sort=<skill|stamina|salary|id>] [order=<asc|desc>] [limit=<1..100>]` lists matching athletes.
- `LEADERBOARD metric=<rating|wins|budget|roster> [order=<asc|desc>] [limit=<1..100>]` ranks teams.
- `ROLLBACK steps=<1..1000>` restores the most recent journaled states.

## Exact Rules

Training costs 10 credits. `offense` grants +3 skill and -1 stamina; `defense`
grants +1 skill and +2 stamina; `condition` grants -1 skill and +4 stamina.
All stats are clamped to 0..100.

Athlete score is `3*skill + stamina`. Team power is the sum of the three best
athlete scores plus `5 * roster_size`. Home points are `5 + power/10`; away
points are `power/10` using integer floor division. A points tie is resolved by
total stamina, then total skill, then lexicographically smaller team id.

Filter statistics use integer floor division. For `n` values, the median is the
middle value (or floored mean of the two middle values when `n` is even), the
P90 is the `ceil(0.9*n)`-th smallest value, and outliers are values greater than
`mean + 15`.

## Errors

`ERR SYNTAX` covers unknown commands/options and malformed tokens.
`ERR ARG` covers missing or out-of-range arguments.
`ERR CONFLICT` covers duplicate ids. `ERR NOT_FOUND` covers missing teams or
athletes. `ERR BUDGET` covers insufficient credits. `ERR EMPTY` covers matches
without three players and rollback with an empty journal.
