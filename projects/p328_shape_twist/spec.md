# Shape Twist — deterministic silhouette fitting engine

Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
All errors print `ERR <CODE>` and keep the process alive (exit code stays 0).

## Model
Board is `w` x `h` cells, coordinates `x` in `[0,w)`, `y` in `[0,h)`, origin top-left.
`INIT <w> <h> <mask>` builds the silhouette target set from one of:
`FULL` (every cell), `RING` (border cells), `DIAG` (cells with `x==y`),
`CORNER` (cells at the four corner blocks), `HALF` (cells with `x >= w/2`).
`w`,`h` must be in `1..40`.

## Pieces
`PIECE <id> <kind> <rot> <flip>` registers an unplaced inventory piece.
`id`: 1..16 chars of `[A-Za-z0-9_-]`, unique. `kind` in `S`(2x2 square), `T`(right
triangle of 5 cells), `C`(5-cell circle plus). `rot` in `0..3`, `flip` in `0..1`.
Footprint = base cells mirrored on x when flip=1, then rotated clockwise `rot`
times with `(x,y) -> (y,-x)`, then normalized so min x and min y are 0 and
sorted by `(y,x)`. Square and circle are rotation invariant; triangles differ.

## Placement
`PLACE <id> <x> <y>` anchors the footprint at `(x,y)` (anchor is the normalized
footprint origin). Validation for every footprint cell in sorted order:
out of board -> `ERR BOUNDS`; not a silhouette cell -> `ERR MISFIT`; already
covered -> `ERR OCCUPIED`. Unknown id -> `ERR PLACE`; already placed ->
`ERR PLACED`. Success marks all footprint cells occupied.

## Commands / output
- `INIT` -> `OK INIT <w> <h> <targets>`   (errors `ERR ARGS`, `ERR INT`, `ERR MASK`)
- `PIECE` -> `OK PIECE <id> <cells>`      (errors `ERR ARGS`, `ERR ID`, `ERR PIECE`)
- `PLACE` -> `OK PLACE <id> <x> <y> <covered> <target>`
- `UNDO [k]` -> `OK UNDO <k> <depth_left>` (default k=1, `ERR UNDO` if k<1 or k>depth)
- `QUERY <x1> <y1> <x2> <y2>` -> `QUERY <targets> <covered> <gaps> <free> <cov_bp>`
  where `cov_bp = covered*10000/targets` (integer floor, 0 when targets==0)
- `RANK <k>` -> header `RANK <shown> <candidates>` then `P <id> <kind> <fits> <bx> <by>`,
  ordered by fitting-anchor count desc, then id ascending; `bx`,`by` is the first
  fitting anchor in y-then-x scan order, `-1 -1` when none. `shown=min(k,candidates)`
- `STATS` -> `STATS pieces=<n> placed=<p> remaining=<r> target=<t> covered=<c> coverage=<bp> history=<d> S=<a> T=<b> C=<c> mean_cells=<m>`
- Commands other than `INIT`/`QUIT` before INIT -> `ERR STATE`.
- Duplicate INIT resets board, pieces and history.

## Determinism
No clocks, no RNG, no file or network I/O. Integer arithmetic only, floor
division on non-negative values, ASCII-only identifiers, explicit tie-breaks.
