# Board Game Puzzle Solver (Lights-Out Engine)

Deterministic stdin -> stdout line protocol engine. Every command is one line.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Invalid input never crashes; it prints one `ERR <CODE>` line and continues.
All arithmetic is exact integer arithmetic; there are no floating point values.

## Board model

A board is `rows x cols` cells, each `0` (light off) or `1` (light on).
Rows and cols are bounded to `1..6`. Pressing cell `(r,c)` toggles the cell
itself plus its four orthogonal neighbours (cross shape, clipped at borders).
A press is an involution: pressing the same cell twice restores the board.

## Commands

### `INIT <rows> <cols>`
Creates a fresh all-off board, clears the undo history and resets statistics.
Out-of-range dimensions -> `ERR DIM`. Bad integer tokens -> `ERR ARG`.
Success -> `OK INIT <rows> <cols>`.

### `SET <r> <c> <v>`
Requires an initialised board, else `ERR STATE`.
`v` must be `0` or `1`, else `ERR VALUE`. Coordinates outside the board ->
`ERR RANGE`. Malformed tokens or wrong arity -> `ERR ARG`.
Records the previous cell value so the change can be undone.
Success -> `OK SET <r> <c> <v>`.

### `CLICK <r> <c>`
Requires a board, else `ERR STATE`. Toggles the cross pattern at `(r,c)`.
Out-of-board coordinates -> `ERR RANGE`. Success -> `OK CLICK <r> <c>`.
Every click is recorded on the undo stack and increments the press counter.

### `UNDO`
Requires a board, else `ERR STATE`. Pops the newest action and replays its
inverse (restore old value for `SET`, press again for `CLICK`).
Empty stack -> `ERR EMPTY`. Success -> `OK UNDO SET` or `OK UNDO CLICK`.

### `SOLVE`
Requires a board, else `ERR STATE`. Computes an optimal press sequence that
turns every light off, using the exact row-chase method: enumerate all
`2^cols` first-row press masks (cols <= 6), then for each row push presses
downwards to clear the row above, and finally verify the last row.
Among all valid solutions pick the fewest presses; ties are broken by
lexicographically smallest row-major press list.
Output: `SOLVE <k>` followed by `k` lines `PRESS <r> <c>` (0-based, ascending
row-major order), or `SOLVE NONE` when the board is unsolvable.
If `k == 0` only the header line is printed. The board is not mutated.

### `STATE`
Requires a board, else `ERR STATE`. Prints `STATE <rows> <cols>` and then one
line per row, each a string of `0`/`1` digits without spaces.

### `COUNT`
Requires a board, else `ERR STATE`. Prints
`COUNT on=<n> off=<m> total=<rows*cols>`.

### `EVAL`
Requires a board, else `ERR STATE`. Prints
`EVAL on=<n> energy=<e> solvable=<0|1>` where `energy` is the sum of
`(r+1)*(c+1)` over all lit cells and `solvable` reports whether `SOLVE`
has a solution.

### `STATS`
Requires a board, else `ERR STATE`. Prints
`STATS presses=<p> sets=<s> undos=<u> solves=<v> depth=<d> on=<n>`
where `depth` is the current undo stack size and `on` the number of lit cells.

### `QUIT`
Stops reading input immediately and exits 0. Extra tokens -> `ERR ARG`.

## Error codes

`ERR CMD` unknown command, `ERR ARG` malformed arguments, `ERR DIM` bad
dimensions, `ERR RANGE` coordinate outside the board, `ERR VALUE` bad cell
value, `ERR STATE` command needs an initialised board, `ERR EMPTY` undo on an
empty history. Errors always exit 0 and do not change state.
