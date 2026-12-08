# Color Swap Challenge — Model-B CLI

## Protocol
Read commands from standard input, one per line. Commands are case-insensitive and
arguments are signed decimal integers. Blank lines are ignored. `QUIT`, `EXIT`, or
EOF terminates with status 0. Every error is printed as `ERR <CODE>` and the
process continues.

## Board
The board is row-major: `y` increases downward and `x` increases rightward. Colours
are integers `1..6`; zero denotes an empty cell left by a clear. A run is a horizontal
or vertical sequence of at least three equal colours. The board must be `3..10` in
each dimension.

## Commands
- `INIT W H MOVES TARGET C1 C2 ...` — start a game using exactly `W*H` colours.
  Replaces any prior game. `MOVES` is `1..500`, `TARGET` is `3..1000`.
- `SWAP X1 Y1 X2 Y2` — swap two orthogonally adjacent, different cells. The swap
  only counts when it creates a match; otherwise the board is restored and
  `ERR NO_MATCH` is printed. A successful swap consumes one move.
- `UNDO` — restore the state immediately before the most recent successful swap.
- `FILTER C` — list cells of colour `C`, in row-major order.
- `BOARD` — render rows and current status.
- `STATS` — render counters, progress basis points, and the top three colour counts.
- `QUIT` — exit.

## Cascade and scoring
After a successful swap all matching cells are cleared simultaneously. Remaining
blocks fall to the bottom of each column and the scan repeats. Cascade `k` begins
at 1 and awards `100 * k` points per cleared cell. The game ends when moves are
exhausted or the target number of cleared blocks is reached.

## Canonical output
- `INIT OK W=.. H=.. MOVES=.. TARGET=..`
- `SWAP OK CHAIN=.. CLEARED=.. SCORE=.. MOVES=..`
- `UNDO OK MOVES=.. SCORE=.. CLEARED=..`
- `FILTER COLOR=.. COUNT=..` then `CELL x=.. y=.. c=..`
- `BOARD W=.. H=..`, one `ROW y=.. ...`, then `STATUS ...`
- `STATS ...`
