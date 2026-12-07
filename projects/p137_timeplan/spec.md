# TimePlan CLI Specification

TimePlan reads whitespace-separated commands from stdin and writes one result per command to stdout. Blank lines are ignored. `QUIT` or EOF exits with status 0. All arithmetic is exact integer arithmetic. Invalid commands never crash the program and print an `ERR <CODE>` line.

## Task model

A task has a unique positive `id`, a deadline `0 <= deadline <= 1000000000`, a duration `1 <= duration <= 1440`, a priority `1 <= priority <= 10`, a progress `0 <= progress <= 100`, and a status (`OPEN` or `DONE`). Tasks are stored in ascending ID order. At most 256 tasks exist at once. Mutation history holds at most 4096 actions.

## Commands

- `ADD id deadline duration priority` creates an OPEN task with progress 0. Prints `OK ADD id`.
- `UPDATE id deadline duration priority` replaces the three scheduling fields of an existing task. Prints `OK UPD id`.
- `DELETE id` removes an existing task. Prints `OK DEL id`.
- `COMPLETE id` marks an OPEN task DONE with progress 100. Prints `OK COMP id`.
- `UNDO [count]` reverts the most recent `count` successful mutations (default 1, range 1..100). It is atomic: if too few history entries exist, nothing is changed. Prints `OK UNDO count`.
- `LIST mode [lo hi]` prints matching tasks in ascending ID order. `mode` is `all`, `open`, or `done`; the optional deadline range is inclusive. Each task prints as `id deadline duration priority progress STATUS`, followed by `END count`.
- `SCHEDULE horizon` greedily plans OPEN tasks in priority order (priority descending, deadline ascending, duration ascending, ID ascending). Each selected task occupies the next contiguous interval. A task is skipped with `SKIP id DEADLINE` if it cannot finish by its deadline, or `SKIP id WINDOW` if it cannot finish inside the horizon. Successful allocations print `SCHED id start end`. Output ends with `END count`.
- `STATS [now]` prints aggregate statistics, one label per line: `COUNT`, `OPEN`, `DONE`, `LOAD` (duration sum of open tasks), `AVGPROG` (floor mean progress of all tasks), `AVGPRI` (floor mean priority of all tasks), `MAXPRI` (maximum priority, 0 when empty), and `OVERDUE` (open tasks with deadline strictly below `now`, default 0).

## Error codes

`ERR SYNTAX` malformed line or wrong argument count. `ERR ARG` non-integer, out-of-range, bad mode, or reversed range. `ERR NOT_FOUND` unknown ID. `ERR DUPLICATE` existing ID on ADD. `ERR CAPACITY` task limit reached. `ERR ALREADY_DONE` completing a DONE task. `ERR NO_HISTORY` request exceeds the undo stack.
