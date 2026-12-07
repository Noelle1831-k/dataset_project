# Language Practice Scheduler — line protocol spec

stdin -> stdout, one command per line. Blank lines ignored. `EXIT`/`QUIT`/EOF end with code 0.
Every invalid input prints `ERR <CODE>` and continues. All numerics are integers.

## Commands

| Command | Form | Success output |
|---|---|---|
| REGISTER | `REGISTER <id> <lang> <skill> <minutes> <difficulty>` | `OK id=<id> status=planned` |
| LOG | `LOG <id> <minutes> <score>` | `OK id=<id> logs=<n> total=<t> score=<s> pace=<bps> overrun=<0\|1>` |
| REMOVE | `REMOVE <id>` | `OK removed=<id> remaining=<n>` |
| FILTER | `FILTER <skill\|any> <minMinutes> <minScore>` | `COUNT <n>` + `ROW ...` lines |
| LEADERBOARD | `LEADERBOARD <k>` | `RANK <pos> id=<id> score=<s> lang=<l>` |
| REPORT | `REPORT <lang>` | `LANG ...` + `MINUTES ...` + `SCORE ...` + `STATUS ...` |
| ROLLBACK | `ROLLBACK <steps>` | `OK rolled_back=<n> journal=<m> entities=<e>` |

Field ranges: id 1..999999, minutes plan 5..600, difficulty 1..5, log minutes 1..600,
score 0..10000 (basis points), k 1..100, lang `[a-z][a-z0-9_]{1,11}`.
Skills: vocab, grammar, listening, speaking, reading, writing.

`LOG` accumulates actual minutes, keeps the best score, marks the session completed.
`FILTER` sorts by score desc then id asc. `LEADERBOARD` uses the same total order.
`REPORT` mean/median/p90 are integer floor values: mean = sum//n, median index
(n-1)//2, p90 index ((n-1)*90)//100 over scores sorted ascending.
`ROLLBACK` undoes the last `steps` journal entries (register/log/remove) and drops them.

## Error codes

`ARGS` wrong token count, `BAD_INT` malformed integer, `BAD_TOKEN` bad language token,
`BAD_SKILL` unknown skill, `BAD_CMD` unknown command, `RANGE` out-of-bounds,
`DUP_ID` id already registered, `NO_ENTITY` unknown id, `EMPTY` empty registry or
empty rollback journal. Exit code is always 0.

## Determinism

No clocks, no RNG, no file I/O. Identical stdin always yields byte-identical stdout.
