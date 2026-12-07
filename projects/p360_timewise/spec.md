# TimeWise — Task Scheduling Engine (line protocol)

Reads commands from stdin, one per line, writes results to stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Unknown commands and invalid arguments print `ERR <CODE>` and never abort the process.

## Task record

`id` (1..999999, unique), `priority` (1..5), `duration` (1..1440 minutes),
`deadline` (0..20000, lower is sooner), `status` (`TODO` | `DONE`), `title` (1..80 chars,
internal whitespace collapsed to single spaces). At most 400 tasks may exist.

## Commands

- `ADD <id> <priority> <duration> <deadline> <title...>` → `OK ADD <id>`
- `UPDATE <id> <priority> <duration> <deadline>` → `OK UPDATE <id>`
- `DEL <id>` → `OK DEL <id>`
- `DONE <id>` → `OK DONE <id>`
- `UNDO` → `OK UNDO <kind> <id>` — reverts the most recent successful mutation
- `PLAN <capacity>` → `PLAN <count> <used> <skipped>` then `ITEM <id> <priority> <duration> <deadline> <title>`
- `RANK <k>` → `RANK <count>` then `ITEM <rank> <id> <priority> <duration> <deadline> <score> <title>`
- `QUERY <status|ALL> <minprio> <maxprio>` → `QUERY <count>` then `ITEM <id> <priority> <duration> <deadline> <status> <title>`
- `STATS` → `STATS <total> <todo> <done> <sumdur> <avgprio> <meddur> <mindeadline>`

## Deterministic rules

- `PLAN` considers only `TODO` tasks, ordered by priority descending, deadline ascending, id ascending.
  Greedy: schedule a task when `used + duration <= capacity`, otherwise skip it and keep scanning.
  `used` is the scheduled minutes, `skipped` the number of TODO tasks not scheduled.
- `RANK` score is exact integer `priority * 10000 - deadline`; ordered by score descending then id ascending;
  `k` is clamped to the number of tasks; ranks start at 1 and all tasks participate.
- `QUERY` filters by status (`ALL` matches everything) and inclusive priority range, listing ids ascending.
- `STATS` uses only non-negative integers: `avgprio` is floor division of the priority sum by total, `meddur`
  is the middle duration or the floor average of the two middle durations, `mindeadline` is -1 for an empty store.
- History depth is 1000 entries; the oldest record is dropped on overflow. Undo restores exact prior state.

## Error codes

`ERR ARG` (malformed numbers / out-of-range values / bad status token),
`ERR CMD` (unknown command), `ERR DUP` (duplicate id), `ERR NOTFOUND` (missing id),
`ERR STATE` (invalid transition such as completing a completed task), `ERR FULL` (capacity),
`ERR EMPTY` (undo with no history).
