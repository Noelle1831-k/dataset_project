# Performance Tracker CLI

All state starts empty. Input is a whitespace-separated line protocol. Blank lines are ignored.
`QUIT` or end of input exits with status 0. Invalid commands print exactly `ERR <CODE>` and do not
change state. Every successful mutation is one undoable history action.

Athlete IDs are positive integers at most 1,000,000. Names are 1..31 ASCII characters made from
letters, digits, underscore, or hyphen. Metric tokens are `speed`, `agility`, `accuracy`, and
`total` where explicitly allowed. Each component metric is in 0..100; `total` is their exact sum
and lies in 0..300. Capacity is 500 athletes.

Commands:
- `ADD <id> <name> <speed> <agility> <accuracy>` -> `OK ADD <id>`
- `SET <id> <metric> <value>` -> `OK SET <id> <metric> <value>`
- `DEL <id>` -> `OK DEL <id>`
- `UNDO` -> `OK UNDO <ADD|SET|DEL> <id>`; empty history -> `ERR EMPTY`
- `LIST` or `LIST <metric> <min>` -> ascending-ID `ATH <id> <name> <speed> <agility> <accuracy> <total>`, or `NONE`
- `TOP <k> [metric]` -> descending metric, ascending ID tie break, `RANK <rank> <id> <name> <value>`, or `NONE`
- `STATS [metric]` -> `STATS metric=<m> count=<n> sum=<s> min=<m> max=<x> mean=<a> median=<d> above75=<c>`
- `QUIT`

`STATS` uses floor integer mean, lower median for even counts, and counts values strictly greater
than 75. Empty statistics are all zero. Codes: `SYNTAX`, `ARG`, `RANGE`, `METRIC`, `DUP`,
`NOTFOUND`, `CAPACITY`, `EMPTY`.
