# TimeOptimizer — Line Protocol Specification

Every command is one line of whitespace-separated tokens. Blank lines are ignored.
`QUIT` (case-insensitive) or EOF terminates the process with exit code 0. Commands are
case-insensitive; arguments are plain unsigned base-10 integers only (no signs, no junk).

## Task model
`id` 1..999999, `dur` 1..100000, `prio` 1..100, `deadline` 0..1000000, `deps` a comma
separated list of existing task ids or `-` for none (max 32 entries, no duplicates, no
self reference). At most 512 live tasks. Task ids are unique.

## Commands
| Command | Arity | Behaviour |
|---|---|---|
| `ADD id dur prio deadline deps` | 5 | Create a task. `ERR DUP` when the id is live, `ERR DEP` when a dependency is missing/self/duplicate, `ERR CAP` when 512 tasks exist. Emits `OK ADD <id>`. |
| `UPD id dur prio deadline deps` | 5 | Full replacement of the four numeric fields and the dependency list. `ERR NOTFOUND` when the id is absent. Emits `OK UPD <id>`. |
| `DEL id` | 1 | Removes the task and drops it from every other task's dependency list. Emits `OK DEL <id>`. |
| `UNDO` | 0 | Restores the snapshot taken before the most recent successful `ADD`/`UPD`/`DEL`. `ERR EMPTY` when no snapshot exists. Emits `OK UNDO`. |
| `PLAN now` | 1 | Greedy single-machine list schedule. Repeatedly pick among tasks whose dependencies are all already scheduled the one with the highest priority, then the earliest deadline, then the smallest id. Start is the maximum of `now` and every dependency finish; finish is `start + dur`. Emits `SCHED <id> <start> <end>` per task in commitment order, then `PLAN count=<n> makespan=<maxEnd-now> late=<count of end>deadline>`. Cycles yield `ERR CYCLE`. |
| `QUERY prioMin dlMax` | 2 | Tasks with `prio >= prioMin` and `deadline <= dlMax`, ascending id. Emits `TASK` lines then `QUERY count=<n>`. |
| `RANK k` | 1 | Top `k` (clamped to the store size, `k >= 1`) by priority descending, deadline ascending, id ascending. Emits `RANK <pos> <id> <prio> <dur> <deadline>` then `RANK count=<m>`. |
| `STATS` | 0 | `STATS count total mean median dur_max dur_min prio_max deadline_min deps`; mean and median are floor integer divisions of non-negative values. |
| `LIST` | 0 | All tasks ascending id, `TASK` lines then `LIST count=<n>`. |

## TASK line
`TASK <id> <dur> <prio> <deadline> <deps>` where deps is `-` or a comma list in stored order.

## Errors
Any invalid input prints one `ERR <CODE>` line on stdout and never aborts the process.
Codes: `ERR SYNTAX`, `ERR ARG`, `ERR DUP`, `ERR NOTFOUND`, `ERR DEP`, `ERR CAP`,
`ERR CYCLE`, `ERR EMPTY`. Exit code is always 0.
