# Party Formation Assistant (Model-B)

Pure stdin -> stdout line protocol. One command per line. Blank lines ignored.
`EOF`, `EXIT`, `QUIT` terminate with exit code 0. Every failure prints `ERR <CODE> ...`
and still exits 0.

## Roles
`TANK`, `HEALER`, `DPS`, `SUPPORT` (exactly these four tokens).

## Commands

| # | Command | Form |
|---|---------|------|
| 1 | REGISTER | `REGISTER cid=<id> role=<ROLE> power=<0..1000> synergy=<0..1000> tier=<1..5>` |
| 2 | UPDATE | `UPDATE cid=<id> field=<power\|synergy\|tier> value=<int>` |
| 3 | REMOVE | `REMOVE cid=<id>` |
| 4 | FORM | `FORM pid=<id> members=<cid,cid,...>` (1..5 members, comma separated, no spaces) |
| 5 | EVAL | `EVAL pid=<id>` evaluates one party; bare `EVAL` prints aggregate stats |
| 6 | LEADERBOARD | `LEADERBOARD k=<1..128>` |
| 7 | ROLLBACK | `ROLLBACK n=<1..32>` |

`<id>` is 1..16 chars of `[A-Za-z0-9_]`. Ids are case sensitive.

## Success output
```
OK REGISTER cid=<cid> role=<ROLE> total=<active chars>
OK UPDATE cid=<cid> field=<field> value=<value>
OK REMOVE cid=<cid> parties_touched=<n> total=<active chars>
OK FORM pid=<pid> members=<n>
OK EVAL pid=<pid> score=<s> avg_power=<ap> avg_sync=<as> roles=<d> harmony=<h> members=<n> alerts=<list|NONE>
OK STATS chars=<n> parties=<m> mean_power=<mp> median_power=<med> mean_sync=<ms> top_score=<ts> top_pid=<pid|NONE>
OK LEADERBOARD k=<k> shown=<n>
RANK <i> pid=<pid> score=<s> roles=<d> harmony=<h>
OK ROLLBACK n=<applied> seq=<remaining journal entries>
```

## Scoring (exact integer, no floats)
`avg_power = sum(power)//n`, `avg_sync = sum(synergy)//n`,
`roles` = distinct roles, `harmony` = pairs `(i<j)` with `abs(synergy_i - synergy_j) <= 200`.
`score = avg_power*2 + avg_sync + roles*150 + harmony*40`.

Leaderboard order: `score` desc, then `harmony` desc, then `roles` desc, then `pid` asc.

## Alerts (joined with `+`, or `NONE`)
`LOW_POWER` (avg_power < 300), `ROLE_IMBALANCE` (roles < 3), `NO_SYNERGY` (harmony == 0 and members >= 2).

## Error codes
`ERR SYNTAX ...`, `ERR BAD_ARG ...`, `ERR UNKNOWN cmd=<x>`, `ERR DUP_ID ...`,
`ERR NOT_FOUND ...`, `ERR DUP_PARTY ...`, `ERR DUP_MEMBER ...`, `ERR RANGE ...`,
`ERR BAD_FIELD ...`, `ERR FULL ...`, `ERR EMPTY ...`.
Bad commands never terminate the session and never change state.
