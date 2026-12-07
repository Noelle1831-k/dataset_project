# TaskMaster CLI Specification

TaskMaster is a deterministic, integer-only scheduling engine. It reads one command per line from stdin, writes one or more result lines to stdout, ignores blank lines, and exits with code 0 on EOF or `QUIT`.

## Task state

Each task stores `id`, `name`, `priority` (1..5), `duration` (1..600), `deadline` (1..100000), `status` (`PENDING`, `SCHEDULED`, `DONE`), `start`, and `finish`. IDs are unique positive integers. Names are single tokens of 1..20 characters from `A-Z`, `a-z`, `0-9`, `_`, or `-`.

## Commands

- `ADD <id> <name> <priority> <duration> <deadline>` creates a pending task.
- `UPDATE <id> <priority> <duration> <deadline>` updates a non-done task and resets it to pending.
- `DONE <id> <actual>` marks a non-done task done; `finish` is scheduled start plus actual, or actual for a pending task.
- `DEL <id>` removes any existing task.
- `UNDO` restores the complete state before the most recent successful state change. History depth is 100.
- `LIST <mode> <limit>` lists the top `limit` matching tasks, sorted by priority descending, deadline ascending, duration ascending, then id ascending. Modes are `ALL`, `PENDING`, `SCHEDULED`, `DONE`, and `URGENT` (non-done tasks with deadline minus duration <= 100).
- `SCHED <start>` schedules all pending tasks in rank order into contiguous slots. A task fits only when `cursor + duration <= deadline`; otherwise it is missed and remains pending.
- `STATS` prints deterministic aggregate workload statistics.

## Output and errors

Successful mutations print `OK <COMMAND> <id>` (UNDO prints `OK UNDO`). Scheduling prints one `SLOT <id> <start> <finish>` per placed task, then `SCHEDULED <n> MISSED <m> END <cursor>`. Listing prints `TASK ...` lines then `COUNT <n>`. Statistics print fixed keys.

Invalid input prints one `ERR <CODE>` line and never terminates the session. Codes are `SYNTAX`, `ID`, `EXISTS`, `MISSING`, `ARG`, `STATE`, and `EMPTY`.
