# p147_tile_placer — Tile Placer

Deterministic stdin->stdout tile placement game engine.

## Board
Fixed 7x7 grid, coordinates `r c` with 0 <= r,c < 7. Empty cell is `.`.
Players placed in INIT order, ids P1..Pn (1<=n<=6).

## Commands
- `INIT n` — create board with n players (1..6). Resets everything. -> `OK`
- `PLACE pid r c tile` — tile is uppercase letter A..E (value 1..5).
  Occupied cell or invalid pid or syntax -> `ERR ...`.
  Success -> `OK <gain>` where gain is immediate point gain.
- `PATTERN pid` — returns `PATTERN <pid> <name> <points>` for best pattern of pid.
- `REMOVE pid r c` — removes a tile at (r,c), applies penalty, -> `OK <delta>`.
- `UNDO` — undo last mutating action (PLACE/REMOVE), -> `OK <undo_count>` or `ERR NO_UNDO`.
- `QUERY pid` — `QUERY <pid> <count> <score> <cells>` where cells is `r,c:T;...` sorted r,c; `-` if none.
- `RANK` — `RANK <pid>:<score>,<pid>:<score>,...` descending score then pid asc.
- `STATS` — `STATS <tiles> <played> <undone> <best_score> <mean_score>` integer mean floor.
- `STATE` — 7 rows of 7 chars each, prefixed `ROW r `.
- `QUIT` / EOF — exit 0. Blank lines ignored.

## Scoring
Immediate gain on PLACE: base = tile value (A=1..E=5).
Adjacency bonus: for each orthogonal neighbor tile of same letter `+2`; different letter `+1`.
Line bonus: if placement completes a horizontal run of 3+ identical letters through (r,c), `+3` per cell in that run; same for vertical run. Runs counted orthogonally through the placed cell only.

## Patterns
Evaluated per player over connected components (4-neighbour, same letter).
Component name by size: 1=SINGLE,2=PAIR,3=TRIO,4=QUAD,>=5=CLUSTER.
Component points = size * (letter_value) + (size>=3 ? size*2 : 0).
Best pattern = max points, tie -> smaller size, then lexicographic name.
No tiles -> `PATTERN <pid> NONE 0`.

## REMOVE
Penalty = -(tile value) - 3 if the tile was part of a component of size>=3, else -(tile value). Printed as negative integer.

## Undo
LIFO stack of PLACE (restores empty cell, subtracts gain, decrements played, increments undone)
and REMOVE (restores tile, adds back penalty magnitude, increments undone).
REMOVE itself records onto stack (so UNDO of UNDO chain allowed).
Undo of REMOVE restores the tile and reverses the delta.
