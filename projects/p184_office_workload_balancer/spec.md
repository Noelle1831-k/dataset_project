# Office Workload Balancer

A line-oriented office workload engine. Every command reads from stdin, writes one
or more deterministic lines to stdout, and always exits with status 0. Blank lines
are ignored; `QUIT` or end-of-file terminates the session.

## State

Employees have a positive integer id, a unique token name, a skill token, and a
capacity in minutes. Tasks have a positive integer id, project and skill tokens,
effort minutes, priority 1..5, status (`pending`, `active`, or `done`), and an
assigned employee id (0 while pending). Active effort contributes to workload.

## Commands

- `ADD <emp_id> <name> <skill> <capacity>` creates an employee. Capacity is
  1..100000. Output `OK EMP <emp_id>`.
- `TASK <task_id> <project> <skill> <effort> <priority>` creates a pending task.
  Effort is 1..100000; priority is 1..5. Output `OK TASK <id> PENDING`.
- `SET <task_id> <emp_id>` assigns or reassigns a pending/active task. The
  employee must have the task skill and enough remaining capacity. Output
  `OK TASK <id> EMP <emp_id>`.
- `AUTO <task_id>` assigns a pending task to the eligible employee with the
  smallest active workload, then the smallest id. Output `OK TASK <id> EMP <emp_id>`.
- `DONE <task_id>` completes an active task. Output `OK TASK <id> DONE`.
- `DELETE <task_id>` removes any task. Output `OK DEL <id>`.
- `LIST <ALL|ACTIVE|PENDING|DONE>` prints matching tasks sorted by id, then
  `END <count>`. A task line is
  `TASK <id> <project> <skill> <effort> <priority> <status> <emp_id>`.
- `TOP <k>` ranks employees by workload descending, remaining capacity ascending,
  then id ascending. It prints `TOP <k>`, ranked rows
  `<rank> <id> <name> <load> <remaining>`, and `END <count>`.
- `STATS` prints
  `STATS EMP=<n> TASKS=<n> ACTIVE=<n> DONE=<n> PENDING=<n> EFFORT=<sum> MEAN=<mean> MAX=<max>`
  where MEAN is integer floor effort per active task.
- `UNDO` rolls back the most recent state mutation (not an `UNDO`) and prints
  `OK UNDO`.

## Errors

Invalid input prints exactly `ERR <CODE>` and leaves state unchanged. Codes are
`SYNTAX`, `ARG`, `UNKNOWN`, `DUP_EMP`, `DUP_TASK`, `NO_EMP`, `NO_TASK`,
`CAPACITY`, `SKILL`, `BAD_STATE`, `NOMATCH`, and `EMPTY`.

Token arguments are non-empty, contain no whitespace, and are at most 31
characters. Integers are plain non-negative decimal digits; domain ranges are
checked explicitly.
