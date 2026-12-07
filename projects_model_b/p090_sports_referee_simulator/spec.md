# Sports Referee Simulator (Model-B cohort)

Pure stdin -> stdout line protocol. Blank lines ignored. `EXIT`/`QUIT`/EOF exits 0.
Every malformed line yields `ERR <CODE>` and the engine stays alive.

## Domain

A match holds two teams (`home`, `away`) identified by short string ids (a-z0-9, 1..16 chars).
Each team has `discipline` (0..10000 basis points) and `goals` (integer >= 0).
A match has a `tick` counter starting at 0 and a `severity` mode: `LENIENT`, `STANDARD`, `STRICT`.

## Commands

| Command | Form | Behaviour |
|---|---|---|
| `INIT` | `INIT home=<id> away=<id> mode=<LENIENT\|STANDARD\|STRICT>` | Create match; `OK INIT <home> <away> <mode>` |
| `STEP` | `STEP n=<1..50>` | Advance tick, apply per-tick incident pressure; `OK STEP <tick> <incidents>` |
| `FLAG` | `FLAG team=<id> kind=<FOUL\|OFFSIDE\|CARD\|TIME>` | Issue a decision; adds discipline points, may trigger CARD escalation |
| `UNDO` | `UNDO` | Roll back last state-mutating command; `OK UNDO <tick>` or `ERR EMPTY` |
| `SCORE` | `SCORE team=<id> delta=<1..10>` | Award goals; `OK SCORE <team> <goals>` |
| `STATE` | `STATE` | `STATE tick=<t> mode=<m> home=<g>/<d> away=<g>/<d>` |
| `QUERY` | `QUERY filter=<team\|mode\|kind> value=<v>` | `QUERY <count> <k1=v1 ...>` |
| `STATS` | `STATS` | `STATS flags=<n> fouls=<n> cards=<n> mean=<bp> median=<bp> max=<bp> top=<team>` |
| `EXIT` | `EXIT` | Stop, exit 0 |

## Numbers

All discipline maths is integer basis points, `0..10000`. Weighted incident pressure
per tick is `severity_weight * n` where weights are `LENIENT=1`, `STANDARD=2`, `STRICT=3`.
Card escalation threshold per team is `CARDS_THRESHOLD = 3` flags of kind `CARD`.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR UNKNOWN`, `ERR DUP`, `ERR NOTFOUND`,
`ERR EMPTY`, `ERR STATE`.
