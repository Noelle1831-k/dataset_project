# p311 Transportation Time Tracker

Deterministic stdin -> stdout line-protocol engine. Blank lines ignored. `QUIT` or EOF exits 0.

## Record fields
- `id`: 1..16 chars of [A-Za-z0-9_-]
- `mode`: walk | bike | drive | transit
- `dist`: integer meters, 1..200000
- `start`: integer minute-of-day, 0..1439
- `traffic`: integer congestion percent, 0..100
- `actual`: set by DONE, integer minutes, 0..100000

## Duration model (pure integer, cents-free)
```
speed   = 80 (walk) | 250 (bike) | 600 (drive) | 400 (transit)
base    = ceil(dist / speed)                      = (dist + speed - 1) / speed
delaybp = 0 (walk) | traffic*25 (bike) | traffic*60 (drive) | traffic*45 (transit)
travel  = ceil(base * (10000 + delaybp) / 10000)
wait    = 0 | 0 | 1 | 5 + (start % 6)
duration = travel + wait
delay    = actual - duration   (signed; only available after DONE)
```

## Commands
| Command | Output | Notes |
|---|---|---|
| `ADD <id> <mode> <dist> <start> <traffic>` | `OK <id> <duration>` | `ERR DUP` if id exists; cap 200 records -> `ERR STATE` |
| `UPD <id> <dist> <traffic>` | `OK <id> <duration>` | keeps mode/start, clears actual |
| `DEL <id>` | `OK <id>` | |
| `DONE <id> <actual>` | `OK <id> <delay>` | overwrites actual if repeated (undoable) |
| `UNDO` | `OK <records_after>` | depth cap 256, oldest dropped; `ERR EMPTY` when nothing |
| `RANK <mode|ALL> <k>` | `OK <n>` then `n` lines `<pos> <id> <mode> <duration>` | sort: duration desc, id asc; k=0 means all |
| `STATS <mode|ALL>` | `STATS <n> <total> <mean> <median> <max> <on_time> <delayed>` | mean=total/n floor, median=lower-middle, on_time = actual set and delay<=5, delayed = actual set and delay>5 |

## Error codes (always printed on stdout, exit code stays 0)
`ERR PARSE`, `ERR ARGS`, `ERR MODE`, `ERR RANGE`, `ERR NOENT`, `ERR DUP`, `ERR EMPTY`, `ERR STATE`, `ERR CMD`.

Order of checks: command token -> argument count -> per-field type/range -> mode -> state lookup.
Negative numeric literals are rejected by the integer parser (`ERR RANGE` for `-n`, `ERR ARGS` for non-numeric).
