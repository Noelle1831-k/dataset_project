# Daily Routine Tracker (Model-B)

A deterministic stdin/stdout engine for a 28-slot habit horizon (four weekly cycles,
slot 0 = first Monday). Routines carry an id, name, target minutes, priority, and
weekday schedule. Logs are keyed by slot and overwrite prior values for that slot.

## Commands
- `REGISTER id=<id> name=<token> target=<1..1440> priority=<1..5> days=<MON,TUE,...>`
- `LOG id=<id> slot=<0..27> minutes=<0..1440>`
- `UPDATE id=<id> [target=<1..1440>] [priority=<1..5>] [days=<list>]` (at least one)
- `REMOVE id=<id>`
- `ROLLBACK` (restore the state before the latest mutation)
- `REPORT id=<id>`
- `LEADERBOARD metric=<score|minutes|adherence|streak> limit=<1..10> [priority=<1..5>] [min=<0..100000>]`
- `EXIT` or `QUIT` (also EOF)

Blank lines are ignored. Invalid input prints one `ERR <CODE>` line and keeps running.
Successful mutations increment a monotonic version. Rollback restores the recorded
pre-mutation state. All metrics use non-negative integer floor arithmetic.

## Metric definitions
For each routine over slots 0..27: scheduled slots are those whose weekday is selected.
`met` counts scheduled slots with a logged value at least the target. `adherence` is
`met*10000/scheduled` in basis points. `total` sums logged minutes, `mean` is floored
over logged slots, and `median` is the lower median. `streak` is the longest run of
met scheduled slots in horizon order. `score = adherence + priority*100 + streak*50`.
`status` is NO_DATA with no logs, ON_TRACK at adherence >= 7000, AT_RISK at >= 4000,
otherwise OFF_TRACK. Leaderboard order is primary metric descending, adherence
descending, priority descending, then id ascending.

## Error codes
SYNTAX, BAD_KEY, DUPLICATE_ARG, MISSING_ARG, BAD_VALUE, BAD_ID, BAD_DAYS,
DUPLICATE_ID, NOT_FOUND, EMPTY_JOURNAL, LINE_TOO_LONG, UNKNOWN_COMMAND.
