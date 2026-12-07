# p222_maze_runner — Model-B Protocol Spec

Deterministic turn-based maze puzzle engine. Pure stdin -> stdout line protocol.
Blank lines are ignored. `EXIT`/`QUIT`/EOF terminate with exit code 0. All
errors print `ERR <CODE>` and keep exit code 0; the engine never crashes.

## Terrain model

`INIT level=<1..9> rows=<3..21> cols=<3..21>` defaults to `level=1 rows=9 cols=9`.
A cell `(r,c)` is a wall when `(r*7 + c*13 + level*11) % 17 == 0`; it holds a
star when `(r*5 + c*3 + level*7) % 23 == 0`. Start is `(0,0)`, exit is
`(rows-1, cols-1)`; both are always forced open. The grid is rebuilt from
scratch on every INIT. A repeat INIT after progress is refused.

## Commands

- `INIT [level=..] [rows=..] [cols=..]` -> `OK INIT level=<l> rows=<r> cols=<c> walls=<n> stars=<n>`
- `MOVE d=<N|S|E|W>` -> `OK MOVE at=<r>,<c> steps=<n> star=<0|1>`
- `COLLECT` -> `OK COLLECT stars=<k> total=<n>` (current cell must hold an uncollected star)
- `UNDO n=<k>` -> `OK UNDO steps=<n> undone=<k>` (rolls back the last k journal events, moves and collects alike)
- `STATE` -> `STATE level=<l> at=<r>,<c> steps=<n> stars=<k>/<total> finished=<0|1> score=<n>`
- `QUERY kind=<star|wall|open> sort=<dist|row|col> limit=<k>` -> one `CELL r=.. c=.. kind=.. dist=..` per row then `OK QUERY count=<n>`. `dist` is Manhattan distance from the runner; ties break on `r` then `c`.
- `SCORE` -> `SCORE level=<l> stars=<k> steps=<n> finished=<0|1> base=<n> bonus=<n> total=<n>`
- `STATS` -> `STATS moves=<n> collects=<n> undos=<n> stars=<k> mean=<n> median=<n> p95=<n>`

## Integer scoring

`base = stars*120`, `bonus = 0` unless finished, then
`bonus = level*50 + max(0, (rows+cols)*4 - steps*2)` and total floors at 0:
`total = max(0, base + bonus - steps*3)`. All values are integers.

## Error codes

`ERR NO_INIT`, `ERR BAD_ARG`, `ERR BOUNDS`, `ERR WALL`, `ERR FINISHED`,
`ERR NO_STAR`, `ERR UNDO_RANGE`, `ERR UNKNOWN`.
