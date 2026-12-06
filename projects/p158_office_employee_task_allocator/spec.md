# Office Employee Task Allocator

Deterministic line-protocol CLI. One command per line, blank lines ignored,
`EOF` or `QUIT` terminates with exit code 0. Every invalid input prints a
single `ERR <CODE>` line on stdout and still exits 0. All arithmetic is exact
integer arithmetic; no floating point is used anywhere.

## Commands

### `EMP <id> <name> <skills> <capacity>`
Create an employee. `id` 1..1000000, `name` a word of at most 24 characters
(letters, digits, `_`, `-`), `skills` a comma-separated list of 1..8 words of
at most 16 characters, `capacity` hours 1..10000.
Output `OK EMP <id> <name> cap=<capacity> skills=<count>`.
Errors: `ERR PARSE`, `ERR RANGE`, `ERR DUP_EMP`, `ERR FULL`.

### `TASK <id> <title> <skill> <hours> <priority> <deadline>`
Create a task. `id` 1..1000000, `title` a word of at most 32 characters,
`skill` a word of at most 16 characters, `hours` 1..1000, `priority` 1..5,
`deadline` 0..100000.
Output `OK TASK <id> title=<title> skill=<skill> h=<hours> p=<priority> d=<deadline>`.
Errors: `ERR PARSE`, `ERR RANGE`, `ERR DUP_TASK`, `ERR FULL`.

### `ASSIGN <task_id> <employee_id>`
Assign or re-assign a task to an employee. A task may be moved from another
employee. The employee must own the required skill and the active load
(sum of hours of assigned, not completed tasks) must stay within capacity.
Output `OK ASSIGN T<task> -> E<employee> util=<basis_points>` where the
utilization is floor(load * 10000 / capacity) after the assignment.
Errors: `ERR PARSE`, `ERR NO_TASK`, `ERR NO_EMP`, `ERR DONE`, `ERR ALREADY`,
`ERR SKILL`, `ERR CAPACITY`.

### `MOVE <task_id>`
Release the employee currently holding the task.
Output `OK MOVE T<task> free`. Errors: `ERR PARSE`, `ERR NO_TASK`,
`ERR NOT_ASSIGNED`.

### `PROG <task_id> <percent>`
Advance completion, `percent` 0..100, strictly greater than the current value.
Reaching 100 marks the task `DONE` and releases its load.
Output `OK PROG T<task> pct=<percent> state=<OPEN|DONE>`.
Errors: `ERR PARSE`, `ERR NO_TASK`, `ERR RANGE`, `ERR NOT_ASSIGNED`, `ERR STATE`.

### `REPORT <mode> [args]`
- `REPORT EMP` — employees by ascending id:
  `EMP <id> <name> cap=<cap> load=<load> free=<free> tasks=<active> util=<bp>`
- `REPORT TASKS` — tasks by ascending id:
  `TASK <id> <title> <skill> h=<h> p=<p> d=<d> emp=<id|-> pct=<pct> state=<S>`
- `REPORT EMP <employee_id>` — header
  `EMP <id> <name> load=<load>/<cap> tasks=<active>` followed by tasks of that
  employee ordered by deadline asc, priority desc, id asc.
- `REPORT OVERDUE <day>` — header `OVERDUE <day> count=<n>` followed by open
  tasks whose deadline is strictly before `day`, ordered deadline asc, id asc.
- `REPORT RANK <k>` — header `RANK <k> of <n>` (k clamped to employees count)
  followed by `R <rank> E<id> <name> util=<bp> load=<load>/<cap> active=<n>`
  ordered utilization desc, load desc, id asc.
- `REPORT STATS <day>` — aggregate block with counts, overdue, total load,
  total capacity, utilization basis points and priority average (x100).
- `REPORT SEARCH <skill>` — header `SEARCH <skill> count=<n>` followed by tasks
  requiring that skill ordered priority desc, deadline asc, id asc.
Errors: `ERR PARSE`, `ERR RANGE`, `ERR NO_EMP`, `ERR UNKNOWN`.

### `UNDO`
Roll back the most recent successful mutation (`EMP`, `TASK`, `ASSIGN`, `MOVE`
or `PROG`) using a stored inverse delta. Output `OK UNDO <kind>`.
Errors: `ERR UNDO_EMPTY`.

## Determinism
Insertion order never influences output: every listing uses an explicit
multi-key comparator with the entity id as the final tie-break. Capacity,
load and utilization are non-negative integers.
