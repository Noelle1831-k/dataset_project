# Office Task Efficiency Tracker (p228)

Line-protocol CLI: one command per line on stdin, one response group per command on
stdout. Blank lines are ignored. `QUIT` and EOF terminate with exit code 0. All
arithmetic is exact integer arithmetic; every invalid input yields a single
`ERR <CODE>` line and processing continues.

## State

A task has `id`, `name`, `category`, `deadline` (day index >= 0),
`estimate` (minutes >= 1), `spent` (minutes >= 0), `status` in
`OPEN|ACTIVE|DONE`, and `done_day` (-1 while unfinished). Ids are unique words made
of `[A-Za-z0-9_.-]`, at most 32 chars.

Efficiency score (0..1000):

```
raw = estimate * 1000 / (spent > 0 ? spent : estimate * 2)   # integer floor
raw = min(raw, 1000)
if DONE and done_day > deadline: raw -= (done_day - deadline) * 50
score = max(raw, 0)
```

## Commands

| Command | Meaning | Success output |
|---|---|---|
| `ADD id name cat deadline estimate` | create task (status OPEN) | `OK ADD <id>` |
| `LOG id minutes` | add spent time; OPEN becomes ACTIVE | `OK LOG <id> <spent>` |
| `DONE id day` | finish task | `OK DONE <id> <late>` |
| `DEL id` | delete task | `OK DEL <id>` |
| `UNDO` | restore pre-mutation snapshot | `OK UNDO <remaining>` |
| `LIST cat status` | filter + sort by deadline,id | `LIST <n>` rows `TASK ...` `END` |
| `RANK k` | top-k by score desc, id asc | `RANK <n>` rows `R <pos> <id> <score>` `END` |
| `STATS` | aggregate report | `STATS ...`, `TIME ...`, `EFF ...`, `LATE ...` |
| `PLAN day budget` | greedy schedule of unfinished tasks due by day | `PLAN ...` rows `P ...` `END` |

`LIST` accepts `*` as a wildcard for category or status. `ERR` codes are `ARG`
(bad syntax / number / token), `DUP` (duplicate id), `NOENT` (unknown id), `STATE`
(illegal transition, e.g. logging on a DONE task), `EMPTY` (undo with no history),
`CMD` (unknown verb). History keeps at most 128 snapshots.
