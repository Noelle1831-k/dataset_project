# Medical Symptom Tracker Lite

Line protocol on stdin, one command per line, EOF or `QUIT` exits 0.
Blank lines are ignored. Every command prints exactly one record line
(plus `END <count>` for listing commands). All arithmetic is exact
integer arithmetic; no floating point is emitted.

## Record

`id` 1..1000000 unique, `day` 0..999, `symptom` 1..32 chars of
`[a-z0-9_]`, `severity` 1..10, `duration` 1..1440 (minutes).
Store capacity 512 records, history capacity 1024 undo slots.

Risk score: `sev * 1000 + (dur * 1000) // 1440`.

## Commands

| Command | Tokens | Output |
|---|---|---|
| `ADD <id> <day> <sym> <sev> <dur>` | 6 | `OK <id>` |
| `UPDATE <id> <sev> <dur>` | 4 | `OK <id>` |
| `DEL <id>` | 2 | `OK <id>` |
| `UNDO` | 1 | `OK <history_len>` |
| `LIST <sym\|*>` | 2 | `R <id> <day> <sym> <sev> <dur>` ... `END <n>` |
| `RANK <k>` | 2 | `K <id> <risk>` ... `END <n>` |
| `STATS` | 1 | `S count= symptoms= total= mean= median= peak=` + `END 1` |
| `TREND <sym\|*> <w>` | 3 | `T <sym> <n> <bestDay> <meanBps>` + `END 1` |

`LIST` keeps records whose symptom starts with the given prefix,
ordered by severity desc, duration desc, id asc.
`RANK` orders by risk desc, severity desc, duration desc, id asc and
emits at most `k` rows (`k` 1..100).
`STATS` mean severity is basis points (floor of `sum*10000/count`),
median is the integer middle of the sorted severities (floor of the
mean of the two middles for even counts), peak is the symptom with the
largest total severity (lexicographically smallest on ties) or `-`.
`TREND` sorts matching records by (day, id) and slides a window of
`min(w, n)` consecutive records, maximising floor(sum*10000/window),
earliest start wins ties, and reports the day of the window head.
With no match it prints `T <sym> 0 -1 0`.

## Error codes (printed on stdout, exit code stays 0)

`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR BAD_ID`, `ERR BAD_DAY`,
`ERR BAD_SYMPTOM`, `ERR BAD_SEVERITY`, `ERR BAD_DURATION`,
`ERR BAD_K`, `ERR BAD_WINDOW`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR CAPACITY`, `ERR EMPTY_HISTORY`.
