# Project Allocator — CLI Spec

Deterministic, integer-only project-management simulation. Reads commands line by
line from stdin (whitespace separated), writes results to stdout. Blank lines are
ignored. `QUIT` or EOF exits with status 0. Every invalid command prints
`ERR <CODE>` and keeps the session alive.

State: integer `budget`, `spent`, `day`; members (`id`, `skill`, `rate`, busy slot);
tasks (`id`, `skill`, `duration`, `priority` 1..5, `dep` id or `-`, status, member).

Statuses: `PENDING`, `ACTIVE`, `DONE`.

## Commands

| Command | Meaning |
| --- | --- |
| `INIT <budget>` | reset all state, budget >= 0, day = 0 |
| `ADD_MEMBER <id> <skill> <rate>` | add idle member, rate > 0 |
| `ADD_TASK <id> <skill> <duration> <priority> <dep>` | add PENDING task, dep = `-` or existing task id |
| `ASSIGN <task> <member>` | reserve an idle member with matching skill |
| `START <task>` | dependency done and budget >= rate*duration; charges cost, advances day |
| `COMPLETE <task>` | ACTIVE -> DONE, frees member |
| `UNDO` | revert the most recent successful mutation |
| `QUERY TASK <id>` / `QUERY MEMBER <id>` / `QUERY LIST` / `QUERY READY` / `QUERY BUDGET` | read-only inspection |
| `RANK TASKS <k>` / `RANK MEMBERS <k>` | deterministic top-k ordering |
| `STATS` | aggregate report line |

## Deterministic orderings

* task ranking: priority desc, duration asc, id asc (DONE excluded)
* member ranking: completed count desc, rate asc, id asc
* `QUERY LIST` and `QUERY READY`: id ascending

## Error codes

`SYNTAX`, `ARG`, `DUP`, `NOTFOUND`, `SKILL`, `BUSY`, `DEP`, `BUDGET`, `STATE`,
`HISTORY`, `UNKNOWN`.

Rating (integer 0..100) = average of completion ratio and priority*duration
weighted ratio, both computed with floor division on non-negative values.
