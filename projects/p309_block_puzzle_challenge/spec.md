# Block Puzzle Challenge - CLI Specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic. Every error prints `ERR <CODE>` on
stdout and still exits 0.

## State

* `size` in `[6, 10]`, grid is `size x size`, cell value 0/1.
* `score`, `steps` (number of successful placements in the current game).
* `seq_pos` (placement counter used to derive the three offered pieces).
* `offset = (game_id * 2) % 9`, so offers are deterministic per game.
* History stack of snapshots (capacity 1024, oldest entry dropped when full).
* Leaderboard of finished games: `(game_id, score, steps)`.

## Pieces (9 fixed shapes, index = table order)

```
0 I  0,0 0,1 0,2 0,3
1 O  0,0 0,1 1,0 1,1
2 T  0,0 0,1 0,2 1,1
3 L  0,0 1,0 2,0 2,1
4 S  0,1 0,2 1,0 1,1
5 J  0,0 0,1 1,1 2,1
6 Z  0,0 0,1 1,1 1,2
7 P  0,0 0,1 1,0
8 D  0,0 0,1
```

Offer slot `i` (0..2) at the current counter is `PIECES[(offset + seq_pos + i) % 9]`.

## Commands

| Command | Meaning |
| --- | --- |
| `INIT <size>` | Finish the running game (if any) and start a new one. |
| `OFFER` | Print the three offered pieces for the current turn. |
| `PLACE <slot> <row> <col>` | Place offered piece with top-left at (row,col). |
| `UNDO` | Restore the state before the last successful PLACE. |
| `STATE` | Print the whole grid plus a summary line. |
| `CELL <row> <col>` | Print one cell occupancy flag. |
| `SCORES [k]` | Print the top-k leaderboard (default 5, range 1..20). |
| `STATS` | Print aggregate statistics over finished games. |

### Responses

```
INIT size=<n> game=<g>
PIECE <slot> <name> <r,c;r,c;...>        (one line per slot, then END OFFERS)
PLACED rows=<r> cols=<c> gain=<g> score=<s> steps=<t>
GAMEOVER game=<g> score=<s>              (extra line when the grid becomes full)
UNDO score=<s> steps=<t>
GRID <size> / ROW <i> <mask> / STATE size=.. score=.. steps=.. filled=.. game=.. active=..
CELL <r> <c> <0|1>
RANK <pos> <game> <score> <steps> / TOTAL <n>
STATS games=.. total=.. best=.. worst=.. mean=.. median=..
```

Masks use `#` for filled and `.` for empty.

### Scoring

`gain = cells + lines * (10 * size) + lines * lines * 3`, where `cells` is the
piece size and `lines = cleared_rows + cleared_cols`. A cell removed by both a
row and a column clear is removed once.

### Error codes

`ERR BAD_CMD`, `ERR ARGS`, `ERR RANGE`, `ERR OVERLAP`, `ERR NO_OFFER`,
`ERR NO_GAME`, `ERR NO_HISTORY`.
