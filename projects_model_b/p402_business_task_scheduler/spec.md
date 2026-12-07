# Business Task Scheduler (Model-B)

Pure stdin to stdout line protocol. Every line is one command; blank lines are
ignored. `EXIT`, `QUIT`, and end-of-file terminate with status 0. Errors print
one `ERR <CODE>` line and never terminate the session.

## Entities

A task has `id`, `owner`, `priority` (1..5), `effort` (15..480 minutes),
`due` (1..365), and `progress` (0..100). Status is derived:
`PENDING` at 0, `DONE` at 100, otherwise `ACTIVE`.

Identifiers are 1..16 characters from letters, digits, `_`, `-`. Owner names
are 1..12 characters from the same alphabet. Command and key names are
case-sensitive canonical uppercase/lowercase as shown below.

## Commands

- `REGISTER id=<id> owner=<owner> priority=<1..5> effort=<15..480> due=<1..365>`
  creates one task with progress 0.
- `UPDATE id=<id> [priority=<n>] [effort=<n>] [due=<n>] [progress=<0..100>]`
  validates all supplied fields first, then applies them atomically.
- `ASSIGN id=<id> owner=<owner>` changes ownership.
- `PROGRESS id=<id> delta=<-100..100>` adds delta and clamps progress to 0..100.
- `FILTER [owner=<owner>] [status=<PENDING|ACTIVE|DONE>]
  [min_priority=<1..5>] [due_before=<1..365>]` prints a count and matching
  tasks ordered by priority descending, due ascending, id ascending.
- `LEADERBOARD top=<1..20>` prints team metrics followed by owner ranks.
  Owner score is total progress times 100 divided (floor) by assigned tasks;
  load is priority times effort times remaining percent divided by 100.
  Ranks order by score descending, done descending, load ascending, owner
  ascending. `top` limits the owner rows, not the team totals.
- `ROLLBACK steps=<1..1000>` restores the state preceding the last `steps`
  successful mutations and truncates the journal accordingly.

## Outputs

Successful mutations use `OK <COMMAND> ...`; queries start with their query
name. Filtered tasks are `TASK id=... owner=... priority=... due=... effort=...
progress=... status=...`. Leaderboard ranks are `RANK rank=... owner=...
score=... done=... active=... load=...`. Team totals are
`LEADERBOARD count=... tasks=... pending=... active=... done=... mean=...
median=... p90=... outliers=...`.

## Error codes

`ERR SYNTAX` unknown command or malformed line, `ERR ARG` missing, duplicate,
or unknown key, `ERR RANGE` numeric/domain value out of bounds, `ERR DUPLICATE`
task id already present, `ERR NOT_FOUND` unknown task, `ERR EMPTY` rollback
beyond journal history. All errors use exit code 0.
