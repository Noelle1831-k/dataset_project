# Shape Shifter (Model-B)

Deterministic stdin/stdout puzzle engine. Commands are single lines of
whitespace-separated `key=value` fields. Blank lines are ignored; `EXIT` and
`QUIT` stop the process with status 0. Invalid input prints one `ERR <CODE>`
line and processing continues.

## Board model

`INIT rows=R cols=C pattern=P` resets the puzzle. R and C are 1..6. P is a
comma-separated list of exactly R*C cells in row-major order. A cell is `.` or
one of `S` (square), `T` (triangle), `C` (circle) followed by a required
rotation digit 0..3, for example `S0,T2,C3,.,.,.`. A target slot is scored
EXACT (100) when position, shape and rotation match, PARTIAL (45) when only
the shape matches, MISMATCH (0) when a different shape occupies the target
cell, and OFF (0) when no target exists at that cell.

## Commands

- `INIT rows=R cols=C pattern=P` creates a fresh board and clears history.
- `PLACE id=ID shape=SHAPE x=X y=Y rot=N` adds a piece.
- `SHIFT id=ID x=X y=Y rot=N` relocates an existing piece.
- `REMOVE id=ID` deletes a piece.
- `UNDO n=N` restores snapshots; default n is 1. History keeps 32 changes.
- `SCORE` reports counts, integer score, fit basis points and piece statistics.
- `LIST shape=... status=... sort=... limit=...` filters and renders pieces.

Shapes accept `S`, `T`, `C` or their full uppercase names. Coordinates must be
inside the board, rotations 0..3, and ids are 1..12 alphanumeric/underscore
characters. Occupied cells cannot collide. At most R*C+8 pieces fit.

## Scoring

Per-piece values are 100/45/0. `score` is their sum. `fit_bp` is
`score * 10000 / (max(1, slots) * 100)`, capped at 10000. Statistics use
integer floor division: mean, lower median, P90 by sorted index
`ceil(0.9*n)-1`, and outliers below `mean / 2`. `SOLVED` requires every target
slot to be EXACT and the number of pieces to equal the slot count. No pieces
is `EMPTY`; every other board is `ACTIVE`.

## LIST order

Default `sort=id` is lexicographic ascending. `fit` sorts descending then id,
`x` by x then y then id, and `y` by y then x then id. `limit` keeps the first
K records after sorting. `count` is the number of matching pieces before the
limit. Output is deterministic and integer-only.
