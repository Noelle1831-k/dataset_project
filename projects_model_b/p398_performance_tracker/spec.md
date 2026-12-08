# Performance Tracker (Model B)

## Protocol

The engine reads one command per line from stdin. Blank lines are ignored. Every
response is one deterministic line on stdout. Invalid input prints `ERR <CODE>`
and never changes state; the process always exits with status `0`. `EXIT`,
`QUIT`, and end-of-input terminate the loop.

Commands use whitespace-separated `key=value` arguments. Keys are lowercase,
names and sports are ASCII tokens (letters, digits, `_`, `-`; at most 24 chars),
and numeric values are plain decimal integers.

| Command | Arguments | Meaning |
| --- | --- | --- |
| `REGISTER` | `name`, `sport` | Add a new athlete with three zeroed metrics. |
| `UPDATE` | `player`, `metric`, `value` | Set one metric (0..100) and journal the previous state. |
| `REMOVE` | `player` | Delete an athlete and their history. |
| `ROLLBACK` | `player`, `steps` | Replay the player back by up to `steps` updates. |
| `FILTER` | `metric`, optional `min`, `limit`, `sport` | Rank matching athletes by score descending, name ascending. |
| `LEADERBOARD` | `metric`, `top` | Best athletes for one metric. |
| `REPORT` | `player` | Totals, floor mean, median, spread, best metric and band. |

## Responses

Successful operations start with `OK <COMMAND>`. Error codes are `SYNTAX`,
`ARG`, `EXISTS`, `NOT_FOUND`, and `EMPTY`. All arithmetic is integer-only.
Rollback snapshots are per-player and bounded by retained update history.
