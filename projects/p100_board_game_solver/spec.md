# Board Game Solver — CLI Protocol

Pure stdin -> stdout line protocol. Blank lines are ignored, `QUIT` or EOF exits 0.
Errors print `ERR <CODE>` and never change state.

## State
- Board of `N` cells (`0 <= pos < N`), each holding an integer resource value `0..9`.
- Players keyed by identifier `[A-Za-z0-9_-]{1,16}` with `pos`, `res` (resources) and `score`.
- History stack of reversible actions, `tick` counter of successful mutations,
  `consumed` counter of collected (positive) cells.

## Commands
| Command | Valid form | Success output |
|---|---|---|
| INIT | `INIT n` (1 <= n <= 100) | `OK INIT <n>` |
| SEED | `SEED pos value` (`0 <= value <= 9`) | `OK SEED <pos> <value>` |
| ADD | `ADD id pos res` | `OK ADD <id> <pos> <res>` |
| MOVE | `MOVE id steps` (`0 < |steps| <= 3`, cost `2*|steps|`) | `OK MOVE <id> <newpos> <gain> <res>` |
| ACT | `ACT id` (cost 1) | `OK ACT <id> <gain> <score>` |
| UNDO | `UNDO` | `OK UNDO <KIND> <id>` |
| QUERY | `QUERY id` | `STATE <id> <pos> <res> <score>` |
| CELLS | `CELLS` | `CELLS <n> <v0> ... <v(n-1)>` |
| EVAL | `EVAL` | one `BEST <id> <step> <eval>` per player, ascending id |
| RANK | `RANK` | `RANK <id> <score> <res>` best first |
| STATS | `STATS` | `STATS <cells> <players> <tick> <total> <mean> <median> <max> <min> <consumed> <best>` |

## Semantics
- `INIT` clears board, players, history, tick and consumed counters. Cell values all 0.
- `SEED` writes a resource value into a cell and is itself undoable (it does not touch
  the `consumed` counter).
- `ADD` rejects duplicate ids, unhealthy positions and negative resources.
- `MOVE` clamps the destination into `[0, N-1]`; the player pays `2*|steps|` resources and
  collects the destination cell value (the cell becomes 0). Moving into an empty cell yields 0 gain.
- `ACT` collects the current cell (cost 1). An empty current cell is `ERR EMPTY`.
- Empty board states answer `RANK NONE`, `EVAL NONE`, `BEST <id> NONE 0` when a player cannot pay any move.
- `EVAL` scores candidate steps `-3..3` (excluding 0) by `cell(dest)*10 - cost*3`, plus `6` for
  reaching the last cell, minus `4` when clamping wastes movement. Ties pick smaller `|step|`,
  then the smaller signed step. Unaffordable candidates are skipped.
- `RANK` orders by score desc, resources desc, id asc.
- `STATS` uses integer arithmetic only: `total`, `mean = total // players`,
  `median` = middle value or `(lo+hi)//2`, `best` = highest remaining cell value.

## Error codes
`SYNTAX`, `UNKNOWN`, `NOBOARD`, `RANGE`, `ARG`, `DUP`, `NOTFOUND`, `RESOURCE`, `EMPTY`, `NOHIST`.
