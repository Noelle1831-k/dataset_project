# City Mapper — Line Protocol Spec

Headless multi-modal route-network engine. Input arrives on stdin, one command
per line; blank lines are ignored; `QUIT` or EOF terminates with exit code 0.
All arithmetic is exact non-negative integer arithmetic (metres and seconds).

## State

A leg is `(id, mode, src, dst, dist, dur)` with `mode` in
`WALK|BIKE|BUS|RAIL`, `1 <= dist,dur <= 1000000000` and bare stop labels of at
most 15 ascii alphanumeric/`-`/`_` characters. Ids are allocated from 1 and are
never reused.

## Commands

| Command | Meaning | Success output |
|---|---|---|
| `ADD <mode> <src> <dst> <dist> <dur>` | create a leg | `OK <id>` |
| `UPD <id> <dist> <dur>` | overwrite distance/duration | `OK <id>` |
| `DEL <id>` | delete a leg | `OK <id>` |
| `LIST <mode> <limit>` | live legs of a mode with `dist <= limit`, ascending id | `ROW <id> <mode> <src> <dst> <dist> <dur>` per leg, then `END <count>` |
| `ROUTE <src> <dst>` | cheapest itinerary of one or two legs (no repeated leg) | `ROUTE <n> <dur> <dist> <ids...>` |
| `RANK <mode> <k>` | best `min(k,count)` legs by exact speed `dist/dur`, ties by shorter duration then id | header `RANK <m>`, rows `R <rank> <id> <speed_bp> <dist> <dur>`, `END <m>` |
| `STATS` | per-mode count/sums/integer mean/upper median, then total | `S <mode> <count> <sum_dist> <sum_dur> <mean> <median>` lines, then `TOTAL <count> <sum_dist> <sum_dur>` |
| `UNDO` | roll back the most recent ADD/UPD/DEL | `OK <id>` |
| `QUIT` | stop | (no output) |

Route selection: minimum total duration, then fewest legs, then lexicographically
smallest id sequence, then smaller total distance. No candidate gives
`ERR NO_ROUTE`; `src == dst` gives `ERR SAME_STOP`.

## Errors (stdout, exit code 0)

`ERR UNKNOWN_CMD`, `ERR BAD_ARGS`, `ERR BAD_MODE`, `ERR BAD_ID`,
`ERR NOT_FOUND`, `ERR NO_ROUTE`, `ERR SAME_STOP`, `ERR EMPTY_HISTORY`.
Malformed, negative, zero-where-positive, or out-of-range numbers map to
`ERR BAD_ARGS`.

## Example

```
ADD WALK A B 1200 900
RANK WALK 5
ROUTE A B
UNDO
QUIT
```
