# Cross Country Challenge -- CLI contract

Pure line-oriented stdin/stdout simulator. Blank lines are ignored. `QUIT`
prints `BYE`; EOF also exits with status 0. Every malformed command prints an
`ERR <CODE>` line and continues. All arithmetic is exact non-negative integer
arithmetic.

## Commands

- `INIT <track_len>` -- reset the race, set `track_len` in `1..1000000`, clear
  vehicles and clock. INIT itself is undoable (when history has room).
- `ADD <id> <speed> <fuel> <grip>` -- add a vehicle. `id` is 1..16 chars from
  `[A-Za-z0-9_]` and unique; speed `10..300`, fuel `10..1000`, grip `1..100`.
  Capacity is 64 vehicles.
- `STEP <id> <throttle>` -- one race tick for that vehicle. Throttle is
  `0..100`. Terrain is chosen from the current progress: segment
  `progress // 100`, code `segment % 4` (0 gravel, 1 mud, 2 rock, 3 sand).
- `UNDO <n>` -- restore the state from `n` state-changing commands ago.
  `1 <= n <= history depth <= 1024`. UNDO is not itself undoable.
- `QUERY <id>` -- report one vehicle and its current terrain.
- `RANK [top_k]` -- deterministic ranking; optional `top_k` is `1..64`.
- `STATS` -- aggregate race statistics.
- `QUIT` -- print `BYE` and stop.

All commands except INIT and QUIT require a successful INIT first.

## Terrain and integer step formula

Basis points: gravel 10000, mud 7000, rock 5500, sand 8000.

```
bp = terrain_bp(progress)
base = speed * throttle * bp * (50 + grip)
dist = base // 100000000
dist = dist * (120 - damage) // 120
need = throttle // 10 + dist // 25 + 1
if fuel >= need: fuel -= need
else if fuel > 0: dist //= 2; fuel = 0; shortage = 1
else: dist //= 4; shortage = 1 (+ only for throttle > 0)
risk = throttle * (10000 - bp) // 10000
gain = (risk * (100 - grip) // 100) // 6 + shortage
damage = min(100, damage + gain)
progress = min(track_len, progress + dist)
ticks += 1; clock += 1
```

If the new progress equals `track_len`, the vehicle becomes finished and its
`finish_time` is the new global clock. A finished vehicle cannot STEP again.
Failed commands do not change state and do not advance the clock or history.

## Outputs

```
OK INIT <track_len>
OK ADD <id>
OK STEP <id> <dist> <progress> <fuel> <damage> <finished>
OK UNDO <n> <clock> <count> <depth>
STATE <id> <progress> <fuel> <damage> <ticks> <finished> <finish_time> <terrain>
RANK <shown> <total>
RANK <pos> <id> <progress> <fuel> <damage> <finished> <finish_time>
STATS <count> <finished> <leader> <avg_progress> <avg_damage> <avg_fuel> <clock>
BYE
```

Ranking order: progress descending, finish_time ascending, damage ascending,
then id ASCII-ascending. STATS averages use floor division over all vehicles;
leader is `-` when empty.

## Error codes

`ERR LINE`, `ERR ARG_COUNT`, `ERR TYPE`, `ERR RANGE`, `ERR ID`, `ERR DUPLICATE`,
`ERR CAPACITY`, `ERR UNKNOWN`, `ERR NO_INIT`, `ERR FINISHED`, `ERR HISTORY_FULL`,
`ERR UNDO_RANGE`, `ERR UNKNOWN_CMD`.
