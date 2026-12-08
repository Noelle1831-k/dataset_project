# TimeMaster (Model-B)

TimeMaster is a deterministic stdin/stdout management simulation for planning a
finite time budget. Every command consumes one input line and emits zero or more
canonical lines. Invalid input yields `ERR <CODE>` and the process continues.

## Commands

- `INIT budget=<1..10000>` resets the session, tasks, journals, and budget.
- `ADD id=<id> duration=<1..600> priority=<1..9> [deadline=<0..10000>] [name=<token>]`
  creates a pending task. Ids are 1..16 chars starting with a letter. Planned
  durations may not exceed the budget.
- `PROGRESS id=<id> delta=<1..600>` records effort. Used effort may not exceed the
  budget and completed tasks reject further effort. Status becomes active at the
  first minute and done at the duration.
- `REMOVE id=<id>` removes only a pending task.
- `ROLLBACK steps=<1..200>` reverses the latest successful mutations; rejected
  requests change nothing.
- `FILTER [status=pending|active|done] [min_priority=<0..9>] [sort=id|deadline|priority|score] [top=<1..1000>]`
  prints matching task rows. Defaults are all statuses, priority 0, score order,
  and top 5. Counts in the header are pre-truncation.
- `REPORT` prints aggregate counters and integer-only score metrics.
- `EXIT` (or `QUIT`) prints `BYE` and ends with status 0. EOF is also success.

## Integer scoring

`ratio_bp = min(progress, duration) * 10000 // duration` and
`score = priority * 1000 + ratio_bp // 10`. All arithmetic is non-negative.
Sorting is descending for score/priority, ascending for id/effective deadline,
with explicit secondary keys; a missing deadline sorts after all real deadlines.
