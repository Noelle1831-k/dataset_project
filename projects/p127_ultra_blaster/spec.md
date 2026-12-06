# Ultra Blaster — CLI Simulation Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `EOF` or `QUIT` exits 0.

## State
Pilot: `px,py` (clamped to sector), `hull` (starts 100, cap 200), `fuel` (from INIT, cap 300),
`level` (1..5), `score`, `credits`, `kills`, `collisions`, `tick`, `over`.
Enemies: stable `id`, `x`, `y`, `hp`, `value`, `alive`.

## Commands
| Command | Args | Behaviour |
|---|---|---|
| `INIT` | w h fuel | reset sector (2..64 each), pilot at 0,0, hull 100, level 1. Replies `OK INIT <w> <h>` |
| `SPAWN` | id x y hp value | add enemy inside sector, unique id, hp 1..9999, value 0..9999. Replies `OK SPAWN <id>` |
| `MOVE` | dx dy | signed deltas -10..10, fuel cost `abs(dx)+abs(dy)`, collide with any alive enemy in Chebyshev range 1, damage `max(2, hp)` to hull. Replies `OK MOVE <x> <y> <hull>` |
| `FIRE` | id | kill enemy within Chebyshev range `2+level`; score += `value + 2*hp`, credits += `value`; every 5 kills level+1 (cap 5). Replies `OK FIRE <id> <score>` |
| `UPGRADE` | kind units | kind in HULL/FUEL/BLASTER, units 1..10; costs 30/15/50 per unit. Replies `OK UPGRADE <kind> <level>` |
| `UNDO` | — | restore previous snapshot. Replies `OK UNDO <tick>` |
| `QUERY` | x y r | alive enemies within Chebyshev `r` (0..30), sorted by distance then id. Header `QUERY <n>` then `E <id> <x> <y> <hp> <dist>` |
| `RANK` | k | top-k alive by threat `2*hp+value` desc, id asc. Header `RANK <n>` then `R <rank> <id> <threat>` |
| `STATS` | — | `STATS tick=<t> ...` single summary line with integer mean/median hp |
| `STATE` | — | `STATE tick=<t> pos=<x>,<y> ... status=<ACTIVE|DESTROYED>` |

## Errors (stdout, exit 0)
`ERR NO_INIT`, `ERR ARGS`, `ERR SYNTAX`, `ERR DOMAIN`, `ERR DUPLICATE`, `ERR NO_TARGET`,
`ERR RANGE`, `ERR FUEL`, `ERR CREDITS`, `ERR CAP`, `ERR EMPTY`, `ERR GAME_OVER`, `ERR UNKNOWN`.

All arithmetic is exact integer; averages use floor division on non-negative values.
