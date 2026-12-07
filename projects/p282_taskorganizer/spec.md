# TaskOrganizer CLI Specification

Line protocol on stdin, one command per line. Whitespace separated tokens.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Invalid input never terminates the engine: it prints a single `ERR <CODE>` line.

## Task record

`id` (ASCII alnum plus `_`/`-`, 1..16 chars), `prio` (1..5), `dur` (1..480 minutes),
`start` (0..100000), `deadline` (start+1..200000), `tag` (1..24 chars),
`progress` (0..100). A task is `done` when progress is exactly 100, else `open`.

## Commands

1. `ADD <id> <prio> <dur> <start> <deadline> <tag>` -> `OK ADD <id>`
   Errors: `ERR ARG` (arity), `ERR DUP` (id exists), `ERR RANGE` (numeric domain),
   `ERR SYNTAX` (non-integer numeric token or malformed id/tag).
2. `UPD <id> <field> <value>` -> `OK UPD <id>`
   fields: `prio|dur|start|deadline|tag`; deadline must stay greater than start.
   Errors: `ERR NOTFOUND`, `ERR FIELD`, `ERR RANGE`, `ERR SYNTAX`.
3. `PROG <id> <delta>` -> `OK PROG <id> <progress>`
   delta in -100..100; progress clamped into 0..100.
4. `DEL <id>` -> `OK DEL <id>`; missing id -> `ERR NOTFOUND`.
5. `UNDO` -> `OK UNDO <id>` restores the state before the last mutation
   (ADD/UPD/PROG/DEL). Empty journal -> `ERR UNDERFLOW`.
6. `LIST ALL|OPEN|DONE|TAG <t>|WIN <a> <b>` -> `COUNT <n>` then rows ordered by
   ascending id: `T <id> <prio> <dur> <start> <deadline> <progress> <status> <tag>`.
   `WIN a b` keeps tasks intersecting `[a,b)`: `start < b` and `deadline > a`,
   requiring `0 <= a < b <= 200000`.
7. `RANK <k>` -> `COUNT <n>` then `<pos> <id> <score>` for n = min(k, open tasks).
   Score = `prio*1000 + (100-progress)*3 + (600 - min(dur,600))`;
   order: score descending, then id ascending. k in 1..100.
8. `PLAN` -> `PLAN <n>` then `<id> <eff_start> <eff_end> <slack>` for open tasks,
   sorted by `(start, dur, id)`. Tasks are packed greedily: `eff_start = max(start,
   cursor)`, `eff_end = eff_start + dur`, `cursor = eff_end`, `slack = eff_start - start`.
9. `STATS` -> seven lines:
   `total <n>`, `open <n>`, `done <n>`, `dur <sum>`, `avg <sum/n floor>`,
   `median <upper median dur>`, `top <id>` (highest score, id ascending tie-break; `-` when empty).
