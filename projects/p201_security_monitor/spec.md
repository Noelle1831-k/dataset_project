# Security Monitor — Line Protocol Spec

One command per line on stdin, one block of output lines per command.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.

## Model

Each record is a traffic flow: `id src dst port bytes flags`.
`id` is a positive integer (unique). `src`/`dst` are alphanumeric tokens
(1..16 chars, lowercase preserved). `port` is 1..65535. `bytes` is
0..1000000000. `flags` is a bitmask 0..15:

| bit | meaning |
|-----|---------|
| 1   | inbound |
| 2   | auth failure |
| 4   | external peer |
| 8   | bulk transfer |

## Risk score (pure integer arithmetic)

```
volume = bytes // 4096          (capped at 40)
score  = volume
       + 30 if flags & 2
       + 20 if flags & 4
       + 10 if flags & 8
       + 10 if port <= 1023
       +  5 if flags & 1
score  = min(score, 100)
```

Band: `CRITICAL` if score >= 70, `HIGH` if >= 45, `MEDIUM` if >= 20, else `LOW`.

## Commands

- `ADD <id> <src> <dst> <port> <bytes> <flags>` → `OK ADD <id> <score>`
- `UPD <id> <bytes> <flags>` → `OK UPD <id> <score>`
- `DEL <id>` → `OK DEL <id>`
- `UNDO` → `OK UNDO <ADD|UPD|DEL> <id> <score>`  (score after the rollback;
  `0` when the rollback removed the record)
- `SHOW <id>` → `FLOW <id> <src> <dst> <port> <bytes> <flags> <score> <band>`
- `TOP <k>` → `TOP <n>` then `RANK <rank> <id> <score> <bytes>` lines
  (score desc, bytes desc, id asc; `n = min(k, count)`)
- `Q <port|ALL> <minbytes>` → `Q <n>` then `ROW <id> <src> <port> <bytes> <score>`
  (bytes >= minbytes, id asc)
- `STAT` → `STAT <n> <totalbytes> <mean> <median> <maxscore> <crit> <high> <med> <low>`
  (mean is floor of total/n, median is the lower median, all zero when empty)

## Errors (always `err` on stdout, exit code stays 0)

`ERR ARGS` wrong token count, `ERR NUM` non-integer numeric field,
`ERR RANGE` out of allowed range, `ERR NAME` invalid src/dst token,
`ERR DUP` id already present, `ERR NOENT` id absent, `ERR UNDO` empty undo
stack, `ERR SYNTAX` unknown command.

Valid commands never mutate state when they report an error.
