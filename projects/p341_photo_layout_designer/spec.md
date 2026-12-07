# Photo Layout Designer — CLI Spec

A deterministic symbolic canvas engine. A canvas has a fixed grid `W x H`
(default 1200 x 800, settable by `CANVAS w h`). Photo tiles are rectangles
`x, y, w, h` in integer canvas units, each with a `z` layer, an integer
`border` width and an integer `tone` value `0..255`.

All arithmetic is exact integer arithmetic. Lines are `CMD ARG...` tokens
separated by single spaces; blank lines are ignored. `EOF` or `QUIT` ends the
loop with exit code 0. Any invalid line prints `ERR <CODE>` and the engine
keeps running (exit code stays 0).

## Commands

- `CANVAS <w> <h>` — set canvas size. `1 <= w,h <= 20000`. Rejects if any
  tile already exists (`ERR STATE`). Re-initializes canvas; no undo entry.
- `CREATE <id> <x> <y> <w> <h> <z> <border> <tone>` — create tile. `id` is a
  non-empty token of letters/digits/underscore. `ERR DUP` if id exists.
  `ERR BOUNDS` if `x<0 || y<0 || x+w>CW || y+h>CH`. `ERR RANGE` if
  `w<1 || h<1` or `border<0 || border>64` or `tone<0 || tone>255` or
  `z<0 || z>999`. Records undo entry.
- `MOVE <id> <x> <y>` — reposition; bounds checked against canvas. `ERR ID`.
- `RESIZE <id> <w> <h> <border>` — resize with the same origin; bounds and
  range checks. `ERR ID`, `ERR BOUNDS`, `ERR RANGE`.
- `DELETE <id>` — remove tile. `ERR ID`. Records undo entry.
- `UNDO` — revert the most recent state-changing operation (CREATE, MOVE,
  RESIZE, DELETE). Each undo is itself recorded on a redo stack; un-doing an
  undo re-applies it. `ERR EMPTY` when nothing to undo.
- `LIST` — print `LIST <n>` then, for tiles sorted by `(z asc, id asc)`,
  `TILE <id> <x> <y> <w> <h> <z> <border> <tone>`.
- `QUERY <x> <y>` — print `HIT <n> <ids...>` for tiles containing the point,
  ordered by descending `z` then ascending id; prints `HIT 0` when none.
- `RANK <k>` — print `RANK <n>` then `<pos> <id> <area> <score>` lines for
  the top `k` tiles by descending `area`, then descending `tone`, then
  ascending `id`. `score = area * (tone + 1) // 256`.
- `STATS` — print `STATS <count> <sum_area> <mean_area> <median_area>
  <max_area> <min_area> <coverage_bp>` where `mean_area` is integer floor
  division of `sum_area` by count, `median_area` is the lower median
  (`arr[(n-1)//2]`), `coverage_bp` is
  `sum_area * 10000 // (CW * CH)` (0 when count is 0). When count is 0,
  print `STATS 0 0 0 0 0 0 0`.

All mutating commands (`CANVAS`, `CREATE`, `MOVE`, `RESIZE`, `DELETE`,
`UNDO`) answer with a single `OK` line on success.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR BOUNDS`, `ERR ID`, `ERR DUP`,
`ERR STATE`, `ERR EMPTY`, `ERR CMD`.

## Validation order

1. unknown command -> `ERR CMD`
2. wrong arity / non-integer argument -> `ERR ARG` (blank command line is
   skipped; a command with no args is `ERR ARG` unless it takes none)
3. domain range checks -> `ERR RANGE`
4. geometry / canvas bounds -> `ERR BOUNDS`
5. existence / duplicate -> `ERR ID` or `ERR DUP`
6. state preconditions -> `ERR STATE`

Determinism: no clock, no RNG, no file I/O. Structures use stable sorts only.
