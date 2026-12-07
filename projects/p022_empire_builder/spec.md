# Empire Builder — CLI Protocol Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every error prints exactly one `ERR <CODE>` line on stdout and never aborts the process.

Codes: `ERR SYNTAX`, `ERR ARG`, `ERR RESOURCE`, `ERR DOMAIN`, `ERR EMPTY_HISTORY`.

## Resources and tables

Gold / food / wood start at 0 and are never negative. Each INIT sets them fresh.

| Building | gold | wood | per tick yield |
|----------|------|------|----------------|
| FARM     | 10   | 20   | food +6        |
| MINE     | 15   | 30   | gold +4        |
| LUMBER   | 10   | 15   | wood +5        |
| MARKET   | 20   | 25   | gold +2, food +2 |
| BARRACK  | 25   | 40   | defense +2     |

| Unit    | gold | food | attack | upkeep |
|---------|------|------|--------|--------|
| SPEAR   | 5    | 4    | 3      | 1      |
| ARCHER  | 8    | 3    | 5      | 1      |
| CAVALRY | 12   | 6    | 8      | 2      |

## Commands

- `INIT <gold> <food> <wood>` — resources 0..1000000000, resets turn/buildings/units/history.
  Reply `INIT ok gold=<g> food=<f> wood=<w>`
- `BUILD <TYPE> <count>` — count 1..1000, TYPE in FARM/MINE/LUMBER/MARKET/BARRACK.
  Reply `BUILD <TYPE> <count> total=<n> gold=<g> wood=<w>`
- `TRAIN <TYPE> <count>` — count 1..1000, TYPE in SPEAR/ARCHER/CAVALRY.
  Reply `TRAIN <TYPE> <count> total=<n> gold=<g> food=<f>`
- `RAID <target> <garrison>` — target `[A-Za-z0-9_]{1,16}`, garrison 1..1000000.
  Attack power = 3*SPEAR + 5*ARCHER + 8*CAVALRY.
  WIN when power > garrison: loot gold=4*garrison, wood=2*garrison, losses=garrison//4.
  DRAW when power == garrison: no loot, losses=1.
  LOSS when power < garrison: no loot, losses=garrison//2 + 1.
  Losses are filled from SPEAR, then ARCHER, then CAVALRY and capped at owned units.
  Reply `RAID <target> <WIN|DRAW|LOSS> loot=<gold> loot=<wood> lost=<n>`
- `TICK <n>` — n 1..1000. Per tick: turn+=1, apply yields, subtract upkeep,
  clamp food at 0 and desert one unit (SPEAR then ARCHER then CAVALRY) when food is short.
  Reply `TICK <n> turn=<t> gold=<g> food=<f> wood=<w> deserters=<d>`
- `UNDO` — restore the snapshot pushed before the last BUILD/TRAIN/RAID/TICK.
  Depth is capped at 20. Reply `UNDO ok depth=<remaining>` else `ERR EMPTY_HISTORY`.
- `QUERY BUILDINGS` reply lines `B <TYPE> <count>` for count>0, TYPE ascending.
- `QUERY UNITS` reply lines `U <TYPE> <count>` for count>0.
- `QUERY RES` reply `RES <gold> <food> <wood> <turn> <depth>`
- `QUERY TOP <k>` reply `T <rank> <TYPE> <count>` by count desc then TYPE asc, count>0.
- `QUERY RANGE <lo> <hi>` reply `R <TYPE> <count>` where lo<=count<=hi, TYPE ascending.
- `STATS` — 15 fixed lines `STAT <key> <value>`: gold, food, wood, turn, power,
  defense, upkeep, buildings, units, score, raids, wins, deserters, winrate, depth.
  score = gold//2 + food//3 + wood//4 + power*10 + defense*5 + turn.
  winrate = (wins * 100) // raids, or 0 when raids is 0.
