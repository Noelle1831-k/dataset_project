# Project Allocator -- Model B specification

A deterministic stdin/stdout management-game engine. Commands are case-insensitive;
arguments are lowercase `key=value` tokens. Blank lines are ignored. `EXIT`/`QUIT`
or EOF ends with status 0. Every command, including invalid input, exits 0.

## State
One project (`budget`, `deadline`, `elapsed`, `spent`), a role registry and a task
registry. All values are integers. A snapshot is pushed before every successful
`INIT`, `ROLE`, `ASSIGN`, `ADVANCE` command; `UNDO` pops it.

## Commands and success output
* `INIT budget=<1..1000000000> deadline=<1..1000>`
  -> `OK INIT budget=<b> deadline=<d>`
* `ROLE name=<name> skill=<1..20> rate=<0..100>`
  -> `OK ROLE name=<name> skill=<s> rate=<r>`
* `ASSIGN id=<name> role=<role> effort=<1..1000> priority=<1..5> [dep=<task|->]`
  -> `OK ASSIGN id=<id> role=<role> effort=<e> priority=<p> dep=<dep|->`
* `ADVANCE ticks=<1..100>` -> `OK ADVANCE elapsed=<e>/<d> spent=<s>/<b> done=<n>/<t>`
* `UNDO [steps=<1..1000>]` -> `OK UNDO steps=<n> elapsed=<e>`
* `FILTER [status=all|active|blocked|done|late] [role=<name>] [id=<task>]
  [min_priority=<1..5>] [effort_min=<0..1000>] [effort_max=<0..1000>]
  [sort=priority|id|remaining|status]`
  -> `OK FILTER count=<n>`, one `TASK ...` line per match, then `END`.
* `REPORT` -> `OK REPORT ...`, `WORK ...`, `FIN ...`, `SCORE ...`, role lines,
  `END` (formats below).
* `EXIT` (or `QUIT`) -> no output, stop.

Names are ASCII: 1..16 chars, first letter, then letters/digits/underscore.
Errors are one line `ERR <COMMAND> <CODE>`: `ARG`, `INIT`, `EXISTS`, `ID`,
`ROLE`, `DEP`, `EMPTY`, `RANGE`, `CMD`. Mutations rejected by validation do not
change state and do not record a snapshot.

## Task status
`done` when remaining=0; otherwise `blocked` when dep is set and its task is not
done; otherwise `late` when elapsed >= deadline; otherwise `active`.
Assignment with dep=`-` stores an empty dependency.

## Advance simulation
Snapshot first. For each tick, each role has `skill` capacity. Repeatedly scan tasks
that are not done and whose dependency is done, ordered by priority descending then
id ascending. A role's remaining capacity limits the units granted; the shared budget
also caps units by `(budget-spent)//rate` (rate 0 is free). Grant as many units as
possible, reduce remaining, add `units*rate` to spent and worked, and mark completed
tasks with `done_at` equal to the current one-based tick. Dependencies completed in a
tick become eligible only on the next tick. Finally elapsed increments.

## Report formatting
```
OK REPORT tasks=<t> done=<d> late=<l> blocked=<b>
WORK capacity=<sum(skill)*elapsed> used=<sum(worked)> utilization_bp=<0..10000>
FIN budget=<b> spent=<s> budget_bp=<0..10000> deadline=<d> elapsed=<e> deadline_bp=<0..10000>
SCORE completion_bp=<c> final=<f> rating=<S|A|B|C|D>
STATS mean_effort=<m> median_remaining=<m> p90_priority=<p> outliers=<n>
ROLE name=<n> skill=<s> rate=<r> worked=<w>
END
```
Roles sorted by name. `capacity` uses total role skill multiplied by elapsed.
`completion_bp = done*10000/total` (0 if no tasks); utilization is used*10000/
capacity (0 if capacity 0); budget_bp is max(0,budget-spent)*10000/budget;
deadline_bp is max(0,10000-max(0,elapsed-deadline)*1000). The final score is
`(4500*completion + 2500*utilization + 2000*budget + 1000*deadline)//10000`.
Ratings: S >=9000, A >=8000, B >=7000, C >=6000, otherwise D. All division is
non-negative integer floor division.

## Filter formatting and ordering
Every match emits:
`TASK id=<id> role=<r> status=<s> rem=<n> effort=<e> priority=<p>
 dep=<dep|-> done_at=<tick|->`
`sort=priority` is priority descending, id ascending; `sort=id` id ascending;
`sort=remaining` remaining descending then id; `sort=status` status ascending then
priority descending then id. Default sort is priority. `effort_min`/`effort_max`
bound original effort and are inclusive.
