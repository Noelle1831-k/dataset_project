# Project Tracker — line protocol spec

All input is read line by line from stdin. Blank lines (only spaces/tabs) are ignored.
`QUIT` or EOF terminates with exit code 0. Every diagnostic is printed on stdout.
No floating point is used anywhere; all arithmetic is integer arithmetic.

## Tokens

- `ID`: 1..8 chars from `A-Z`, `a-z`, `0-9`, `_`.
- `PROJECT`: 1..10 chars from the same alphabet.
- `NAME` (assignee): 1..12 chars from the same alphabet.
- `STATUS` is one of `TODO`, `DOING`, `DONE`.
- Integers are decimal, optional single leading `+`/`-`, magnitude <= 1000000000.

## Task record

`id project priority(1..5) estimate_ms(0..1000000) actual_ms(0..1000000) status assignee revs`

## Commands

1. `ADD <id> <project> <priority> <estimate_ms> <assignee>`
   Creates a task with status `TODO`, actual 0, revs 0 and auto-creates the project.
   Errors: `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR CAP`. Success: `OK ADD <id>`.
2. `SET <id> <status>` — forward-only transition `TODO->DOING->DONE`.
   Errors: `ERR ARG`, `ERR NOTFOUND`, `ERR STATE`. Success: `OK SET <id> <status>`.
3. `ASSIGN <id> <assignee>` — reassign; identical assignee is rejected.
   Errors: `ERR ARG`, `ERR NOTFOUND`, `ERR STATE`. Success: `OK ASSIGN <id> <assignee>`.
4. `LOG <id> <ms>` — accumulate worked milliseconds; allowed only when not `TODO`;
   total actual may not exceed 1000000.
   Errors: `ERR ARG`, `ERR RANGE`, `ERR NOTFOUND`, `ERR STATE`. Success: `OK LOG <id> <actual>`.
5. `DEL <id>` — delete a task; the project record survives.
   Errors: `ERR ARG`, `ERR NOTFOUND`. Success: `OK DEL <id> <total_tasks>`.
6. `UNDO [n]` — roll back the last `n` mutations (default 1) using inverse replay.
   The request is all-or-nothing: if `n` exceeds the history depth it fails.
   Errors: `ERR ARG`, `ERR RANGE`, `ERR EMPTY`. Success: `OK UNDO <applied> <depth_after>`.
7. `LIST <project> [status] [min_priority]` — filtered listing ordered by id ascending.
   Rows are `ROW <id> <project> <pri> <est> <act> <status> <assignee> <revs>`, then `END <count>`.
   Errors: `ERR ARG`, `ERR NOTFOUND`.
8. `RANK <project> <k>` — top-k ordered by priority desc, actual desc, estimate asc, id asc.
   Rows are `R<pos> <id> <score>` with `score = priority*1000000 + min(actual,999999)`, then `END <count>`.
   Errors: `ERR ARG`, `ERR RANGE`, `ERR NOTFOUND`.
9. `STATS <project>` — one aggregate line
   `STATS <project> n=<n> done=<d> open=<o> est=<sum> act=<sum> avgpri=<floor mean> medest=<median> over=<count> effbp=<bp>`
   where `over` counts tasks with `actual > estimate` and `effbp = floor(sum_act*10000/sum_est)`
   (0 when `sum_est == 0`). Errors: `ERR ARG`, `ERR NOTFOUND`.

Unknown verbs, wrong arity, or malformed tokens produce `ERR CMD` / `ERR ARG`.
Exit code is always 0; the engine never crashes on malformed input.

## Determinism

No clocks, no randomness, no file or network access. Sorting tie-breaks are total
(priority, actual, estimate, id) so output is stable across all four language ports.
