# TimeMaster — Deterministic Time-Management Simulation

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` prints `BYE` and
exits 0; EOF exits 0 silently. Every malformed input prints one `ERR <CODE>` line on
stdout and keeps the engine alive (exit code stays 0).

## Model

State: `day` (starts 1), `capacity` (daily minutes), `score`, `used_last_day`,
`tasks`, `undo` stack (cap 200).

A task: `id` (1..16 chars, alnum/'_'), `prio` (1..5), `minutes` (1..1440),
`deadline` (1..365), `tag` (1..12 chars, alnum/'_'), `spent` (>=0), `rem` (>=0),
`state` in {ACTIVE, DONE, MISSED}.

`INIT` is required before any other command except `QUIT`.

## Commands

| Command | Success output |
| --- | --- |
| `INIT <cap>` | `OK INIT <cap>` |
| `ADD <id> <prio> <minutes> <deadline> <tag>` | `OK ADD <id>` |
| `UPDATE <id> <prio> <minutes> <deadline>` | `OK UPDATE <id>` |
| `DEL <id>` | `OK DEL <id>` |
| `STEP <days>` | `OK STEP <days> <alloc> <done> <overdue> <score>` |
| `UNDO` | `OK UNDO <LABEL>` |
| `REPORT LIST <tag\|*>` | `OK LIST <n>` then `<n>` lines `TASK <id> <prio> <rem> <deadline> <tag> <state>` |
| `REPORT RANK <k>` | `OK RANK <n>` then `<n>` lines `R <pos> <id> <prio> <rem>` |
| `REPORT STATS` | `OK STATS <total> <active> <done> <missed> <sum_rem> <sum_spent> <avg_prio_x100> <top_tag>` |
| `REPORT TAGS` | `OK TAGS <n>` then `<n>` lines `TAG <tag> <count> <sum_minutes> <sum_spent>` |
| `REPORT STATE` | `OK STATE <day> <cap> <score> <used> <active> <undo>` |
| `QUIT` | `BYE` (exit 0) |

## Scheduling algorithm (`STEP`)

For each simulated day: `avail = capacity`. Candidates are ACTIVE tasks sorted by
`prio` descending, then `rem` ascending, then `id` ascending (a single stable order
per day; `rem` only decreases so the head stays minimal). While `avail > 0` and a
candidate exists: take the head, allocate `m = min(rem, avail)` minutes, add
`m * prio` to the gain, decrement `rem`, increment `spent`, and advance the head when
`rem` hits 0 (that task becomes DONE, `+200` gain, `done++`). Then every still ACTIVE
task with `deadline <= day` becomes MISSED (`overdue++`, `-300` gain). `day` advances.
`score += gain`, `used_last_day` = minutes allocated on the final simulated day.

`UPDATE` resets `spent=0`, `rem=minutes` and revives the task to ACTIVE.

`UNDO` reverts the full state captured before the latest `ADD`/`UPDATE`/`DEL`/`STEP`.
`INIT` clears the stack. Error order for `ADD`/`UPDATE`: arg count, id, prio, minutes,
deadline, tag, then domain lookup.

## Error codes

`SYNTAX`, `ARGS`, `MODE`, `NO_INIT`, `INIT_CAP`, `ID`, `PRIO`, `MINUTES`,
`DEADLINE`, `TAG`, `DUP_ID`, `NO_ID`, `DAYS`, `K`, `UNDO_EMPTY`.

Integers are strict decimal (optional sign, <= 9 digits) and range checked; all
arithmetic is exact integer arithmetic — no floating point anywhere.
