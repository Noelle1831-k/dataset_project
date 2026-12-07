# ThreatHunter — line protocol spec

Engine reads `stdin`, writes `stdout`, exits `0` on `EOF` or `QUIT`. Blank lines
and whitespace-only lines are ignored. Unknown command or bad arity prints
`ERR E_CMD` and mutates nothing. Every error prints `ERR <CODE>` on stdout and
keeps the state unchanged.

## State

Each detection event: `id` (int > 0), `host` (1..32 chars of `A-Za-z0-9_.-`),
`cat` (one of `malware phishing exfil lateral recon c2`), `score` (int 0..1000),
`ts` (int 0..1000000000). `id` is unique. History keeps the inverse of every
committed mutation, at most 64 entries (oldest dropped first).

## Commands

| Command | Form | Success output |
|---|---|---|
| ADD | `ADD <id> <host> <cat> <score> <ts>` | `OK ADD <id>` |
| UPDATE | `UPDATE <id> <field> <value>` (`field` in `score host cat ts`) | `OK UPDATE <id>` |
| DEL | `DEL <id>` | `OK DEL <id>` |
| UNDO | `UNDO` | `OK UNDO <id>` (id of the reverted event) |
| FIND | `FIND <cat\|ALL> <lo> <hi>` | `OK <n>` then `<id> <host> <cat> <score> <ts>` by id asc |
| RANK | `RANK <k> <cat\|ALL>` | `OK <m>` then `<pos> <id> <risk> <score> <host>` |
| HUNT | `HUNT <window> <mincount>` | `OK <h>` then `<host> <maxcount> <start_ts>` |
| STATS | `STATS` | `OK <n> <total> <avg> <median> <max> <min> <cats>` then `<cat> <n> <total>` by cat asc |

`risk = score * (100 + weight(cat))`, weights: malware 50, exfil 40, c2 35,
lateral 25, phishing 15, recon 10. Ranking order: risk desc, score desc,
host asc, id asc. `k` is clamped to the candidate count.

`HUNT window` (1..1000000) and `mincount` (2..1000): for every host, events are
ordered by `(ts, id)` and a two-pointer sliding window finds the largest number
of events whose `ts` span is `<= window`; the reported `start_ts` is the
smallest window start that attains that maximum. Hosts with `maxcount >=
mincount` are printed ordered by `maxcount` desc then `host` asc.

`STATS` uses floor integer division: `avg = total / n`, `median` is the middle
score, or `(a + b) / 2` for an even count. Empty store prints
`OK 0 0 0 0 0 0 0` and no rows. Category rows list only categories in use.

## Error codes

`E_CMD` unknown/malformed command or wrong arity, `E_ID` bad id, `E_HOST`
bad host, `E_CAT` unknown category, `E_SCORE` score out of range, `E_TS`
timestamp out of range, `E_DUP` duplicate id, `E_NOENT` unknown id,
`E_FIELD` unknown update field, `E_RANGE` invalid range/window/k, `E_EMPTY`
undo with empty history.
