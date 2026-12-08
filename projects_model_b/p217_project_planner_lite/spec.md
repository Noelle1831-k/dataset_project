# Project Planner Lite — Model-B engine spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT` / `QUIT` / EOF
terminate with status 0. Every malformed line prints one `ERR <CODE>` line and the
process keeps running. All arithmetic is integer (no floats, no clocks, no RNG).

## Tokens

A line is `CMD key=value key=value ...` split on ASCII whitespace. Command names are
case-insensitive and upper-cased. Keys are lower-cased, 1..16 chars, values 1..47
chars. At most 8 pairs. Unknown key, repeated key, missing `=` or empty value =>
`ERR BAD_ARG` (a token longer than 47 chars also => `ERR BAD_ARG`; a token without
`=` => `ERR SYNTAX`).

`id` must match `[A-Za-z0-9_-]{1,24}`, `title` must match `[A-Za-z0-9_.:-]{1,40}`,
otherwise `ERR BAD_TOKEN`. Integers are base-10, optional sign, at most 12 digits;
non-numeric => `ERR BAD_INT`, out of declared range => `ERR RANGE`.

## Entity

Task: `id`, `title`, `prio` 0..10, `est` 1..100, `due` 0..10000, `status` in
`TODO|DOING|DONE|BLOCKED`, `rev` starting at 1. Registry cap 256, journal cap 128.

`score = prio*100 + est*3 + bonus[status] - due//10` with bonus
`TODO=0, DOING=40, DONE=120, BLOCKED=-60`. Ranking sorts by score desc, prio desc,
due asc, id asc.

Allowed moves: TODO->DOING|BLOCKED, DOING->DONE|BLOCKED|TODO, BLOCKED->TODO|DOING,
DONE->TODO. Same status => `ERR SAME_STATUS`, anything else `ERR BAD_TRANSITION`.

`late` means `due <= tick` and status != DONE.

## Commands

- `ADD id title prio est due` => `OK ADD <id> tick=<tick>`
- `UPDATE id [prio] [est] [due] [title]` (at least one mutable field) =>
  `OK UPDATE <id> rev=<rev>`
- `MOVE id to=<status>` => `OK MOVE <id> <status>`
- `REMOVE id` => `OK REMOVE <id>`
- `TICK n=<1..1000>` => `OK TICK tick=<new> overdue=<late count>`
- `FILTER [status] [prio_min] [due_max]` => `COUNT n` then `TASK <id> <status>
  prio=.. est=.. due=.. score=..` lines, ranked order
- `INSPECT id` => `TASK <id> <status> prio=.. est=.. due=.. score=.. rev=.. title=..`
- `LEADERBOARD k=<1..100>` => `COUNT n` then `RANK <i> <id> score=..`
- `REPORT` => four lines: `REPORT ...`, `EFFORT ...`, `SCORE ...`, `LATE n=..`
- `ROLLBACK n=<1..1000>` => `OK ROLLBACK restored=<m> tick=<t>`; no snapshots =>
  `ERR EMPTY_JOURNAL`

ADD/UPDATE/MOVE/REMOVE push a pre-mutation snapshot (tick included). ROLLBACK pops
up to n snapshots and restores the oldest popped one. Errors: `UNKNOWN_CMD`,
`MISSING_ARG`, `BAD_ARG`, `SYNTAX`, `BAD_TOKEN`, `BAD_INT`, `RANGE`, `BAD_STATUS`,
`DUP_ID`, `CAPACITY`, `NOT_FOUND`, `SAME_STATUS`, `BAD_TRANSITION`, `EMPTY_JOURNAL`.

Mean/median use truncation toward zero (`sign(sum)* (abs(sum)//n)`).
