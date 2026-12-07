# Office Employee Task Allocator

Headless `stdin -> stdout` line protocol. Each non-blank line is one command:
`VERB key=value key=value ...`. All numbers are integers. Every rejection prints a
single `ERR <CODE>` line and keeps exit code `0`. `EOF`, `EXIT`, `QUIT` end the
session with exit code `0`.

## State

- Employee: `ident`, `name`, `skill` (0..100), `capacity` (0..80), `load` (0..capacity)
- Task: `ident`, `title`, `skill` (0..100), `effort` (1..40), `priority` (1..5),
  `progress` (0..100), `status` (`OPEN`, `ACTIVE`, `COMPLETE`), assigned employee

Assignment policy: `employee.skill >= task.skill` and
`employee.load + task.effort <= employee.capacity`. Progress is capped at 100;
reaching 100 marks the task `COMPLETE` and releases its effort from the load.

## Commands

| Command | Arguments | Success output |
| --- | --- | --- |
| `REGISTER` | `emp name skill capacity` | `OK REGISTER emp=E1 skill=80 capacity=20` |
| `ADD` | `task title skill effort priority` | `OK ADD task=T1 skill=40 effort=5 priority=2` |
| `ASSIGN` | `task emp` | `OK ASSIGN task=T1 emp=E1 load=5/20` |
| `AUTO` | none | one `ASSIGN ...` line per placement, then `AUTO assigned=2 skipped=1` |
| `PROGRESS` | `task delta` | `OK PROGRESS task=T1 progress=25 status=ACTIVE` |
| `REMOVE` | `emp` or `task` | `OK REMOVE emp=E1` / `OK REMOVE task=T1` |
| `FILTER` | `status sort order limit` (all optional) | `ROW ...` lines, then `FILTER count=3` |
| `REPORT` | none | `REPORT ...`, `UTIL bps=`, `SKILL_MEAN x100=`, `LOAD_MEDIAN x100=`, `EFFORT_P90 x100=`, `OUTLIERS count=` |
| `ROLLBACK` | `n` required | `OK ROLLBACK undone=2 depth=1` |

### FILTER details

`status` is one of `OPEN`, `ACTIVE`, `COMPLETE`, `ALL` (default `ALL`).
`sort` is one of `task`, `skill`, `effort`, `priority`, `progress`, `emp`, `name`
(default `task`); `order` is `asc` (default) or `desc`. Ties always break on the
task identifier ascending. `limit` is 0..200 (default 200).

Row shape:
`ROW task=T1 emp=E2 status=ACTIVE progress=40 skill=40 effort=5 priority=2`

### AUTO scheduling order

Unassigned tasks are visited by `priority` descending, `skill` descending, then
task identifier ascending. For each task the eligible employee with the smallest
skill surplus wins, ties broken by lower load then identifier ascending. Tasks
with no eligible employee are counted as `skipped`.

### REPORT numbers

All rollups are integers. `UTIL bps` is `total assigned effort * 10000 // total
capacity` (0 when capacity is 0). Means and medians are scaled by 100 and floored.
`EFFORT_P90 x100` uses nearest rank `index = (n - 1) * 90 // 100`. An employee is
an outlier when `load * 100 > mean_load_x100 * 3 // 2`.

## Error codes

`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR MISSING_ARG`, `ERR BAD_ARG`, `ERR RANGE`,
`ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR CAPACITY`, `ERR SKILL`, `ERR STATE`,
`ERR BUSY`.

## Rollback journal

Every state mutation appends one undo record. `ROLLBACK n=K` replays up to `K`
records in reverse order (clamped to the journal depth) and reports how many were
undone plus the remaining depth.
