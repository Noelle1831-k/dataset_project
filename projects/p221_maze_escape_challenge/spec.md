# Maze Escape Challenge

Deterministic standard-input maze engine. Every successful INIT builds one of
five fixed perfect mazes (11x11 through 27x27). The player starts at (1,1)
and escapes at the open cell nearest the lower-right corner.

Commands:
- `INIT <level>`: reset an attempt on level 1..5 and clear undo history.
- `MOVE <N|S|E|W>`: consume one tick; move into an open cell and count a move.
  Walls and boundaries return `ERR BLOCKED`. Reaching the exit records a run.
- `UNDO`: restore the state before the most recent INIT or MOVE.
- `STATE`: print level, row, column, moves, ticks, status and history depth.
- `MAP <r1> <c1> <r2> <c2>`: print the inclusive map rectangle using `#`,
  `.`, `S`, `X`, and `P`.
- `RANK <k>`: list up to k completed runs ordered by ticks, moves, descending
  level, then run id.
- `STATS`: aggregate completed runs with integer floor averages.
- `QUIT`: exit with status 0. Blank lines are ignored; EOF is equivalent.

All errors are printed to stdout as `ERR <CODE>` and never terminate the
process abnormally. Undo snapshots include the run count, so undoing the move
that completed a level also removes that run from rankings and statistics.
