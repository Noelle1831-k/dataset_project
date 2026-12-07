# TeamTask CLI Protocol

Line-oriented stdin -> stdout engine. Blank lines are ignored. `QUIT` or EOF
exits with status 0. Every command prints exactly one response block; invalid
input prints `ERR <CODE>` and never aborts the process.

## Commands

```
MEMBER <mid> <name> <capacity>              -> OK MEMBER <mid>
TASK <tid> <assignee> <prio> <deadline> <estimate> <title...>
                                            -> OK TASK <tid>
ASSIGN <tid> <mid>                          -> OK ASSIGN <tid>
LOG <tid> <minutes>                         -> OK LOG <tid>
STATUS <tid> <TODO|DOING|REVIEW|DONE>       -> OK STATUS <tid>
DEL <tid>                                   -> OK DEL <tid>
UNDO                                        -> OK UNDO <depth> | ERR EMPTY
LIST [ALL|mid] [status]                     -> LIST ... lines then END <count>
RANK <k>                                    -> RANK ... lines then END <count>
STATS                                       -> STATS key=value ...
NOW <day>                                   -> OK NOW <day>
```

## Validation rules

- ids: 1..12 chars from `[A-Za-z0-9_-]`
- member capacity: 0..100000
- priority: 1..5, deadline: 0..100000, estimate: 1..100000
- LOG minutes: 1..100000, accumulated logged capped at 1000000
- title: `title...` tokens joined by single spaces, 1..120 chars
- integer tokens: optional sign, at most 9 digits

## Error codes

`ERR ARG` malformed arity/type/id, `ERR EXISTS` duplicate id, `ERR NOTFOUND`
missing member or task, `ERR STATE` illegal transition (same status, logging
on a DONE task), `ERR RANGE` out-of-range integer, `ERR EMPTY` undo on empty
history, `ERR CMD` unknown command.

## Output rows

```
LIST <tid> <assignee> <status> <priority> <deadline> <progress>
RANK <tid> <priority> <deadline> <progress>
STATS tasks=<n> members=<n> open=<n> done=<n> est=<n> logged=<n> avg_progress=<n> overdue=<n>
```

Progress is `min(100, logged*100/estimate)` with non-negative integer floor
division. RANK orders by priority descending, then deadline ascending, then
task id ascending; `k=0` yields only `END 0`. STATS `avg_progress` is the
integer floor mean over all tasks (0 when empty) and `overdue` counts
non-DONE tasks whose deadline is strictly below the current day.
