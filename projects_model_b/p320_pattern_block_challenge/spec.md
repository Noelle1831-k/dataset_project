# Pattern Block Challenge — Model B Engine Spec

Pure stdin -> stdout. Blank lines are ignored. Commands are ASCII case-insensitive;
argument keys and enum values are lower-case. `EXIT` (or `QUIT`) and EOF stop with status 0.
Any invalid command emits one `ERR <CODE>` line and keeps the process alive.

## Board and blocks

`INIT level=N` builds a rectangular target of `rows = 4 + (N-1)/3` and
`cols = 4 + (N-1)%3`, for N in 1..18. The target area is rows*cols and all cells
must be covered; blocks may not overlap or leave the rectangle. Blocks:
`tri` (1 cell), `rhom` (2 cells), `trap` (3 cells), `hex` (6 cells). A rotation is
0..3 quarter-turns. The anchor is the top-left cell of the normalized footprint.

## Commands

- `INIT level=N` resets the board, block registry, and undo journal.
- `PLACE id=I kind=K rot=R row=Y col=X` creates a placed block.
- `MOVE id=I row=Y col=X [rot=R]` moves an existing placed block; omitted rot is kept.
- `REMOVE id=I` marks an existing placed block removed; ids are never reused.
- `UNDO [steps=N]` restores that many pre-mutation snapshots (default 1).
- `REPORT [kind=K] [status=placed|removed|all] [sort=id|area|kind|pos] [limit=N] [hint=0|1]`
  prints board summary, filtered statistics, optional hint, then sorted `BLOCK` rows.
  `area` sorts descending; all other sorts ascend; ties always break by id ascending.
- `EXIT` / `QUIT` stop cleanly.

## Output

Successful mutation lines start `OK ...`; reports use `REPORT`, `STAT`, `HINT`, and
`BLOCK`. Error codes are exactly: `CMD`, `ARG`, `TYPE`, `BOUNDS`, `NO_INIT`, `DUP`,
`NOT_FOUND`, `OCCUPIED`, `EMPTY`. Statistics are integer-only: percent is basis
points (`coverage*10000/target`), mean and median are areas scaled by 100, and an
outlier is an area strictly greater than twice the scaled mean.

## Level geometry

Levels 1..18 use rows 4..9 and columns 4..6. A complete board has coverage equal
to the target area and `complete=1`.
