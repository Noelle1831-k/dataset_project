# Maze Runner — deterministic CLI specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid request prints one `ERR <CODE>` line and keeps the process alive.

## Grid model
Cells are integers: `0` open, `1` wall, `2` star, `3` exit. A grid has `rows x cols`
cells, `1 <= rows, cols <= 60`. The player starts at `(0,0)`. `INIT` places the exit
at `(rows-1, cols-1)` and re-opens every cell. `MAX_DIM = 60`, history depth 8192.

## Commands
1. `INIT <rows> <cols>` -> `INIT <rows> <cols> <exitr> <exitc>`
   Resets level 1, score 0, every tick/move/blocked/star counter 0 and clears history.
2. `SET <r> <c> <open|wall|star|exit>` -> `OK <r> <c> <typecode>`
   Rewrites one cell. Stars are counted by scanning the grid, never cached.
3. `MOVE <U|D|L|R>` -> `MOVE <r> <c> <score>` on a step onto an open/star cell,
   `BLOCKED <blocked>` when the target is a wall or outside the grid, and
   `WIN <r> <c> <score> <ticks>` when the step lands on the exit.
   Every attempt costs one tick. A successful step increments `moves`. Landing on a
   star adds 10 points, clears the star and increments collected stars. Landing on the
   exit adds a bonus of `max(0, 100 - 2*ticks)` and marks the level completed.
   Each attempt first pushes an undo snapshot.
4. `UNDO` -> `UNDO <r> <c> <score> <ticks>` restores the state before the last MOVE
   attempt (position, score, tick/move/blocked counters, completion flag, collected star).
   Empty history -> `ERR STATE`.
5. `STATE` -> `STATE <level> <row> <col> <score> <ticks> <moves> <stars> <completed>`
   `stars` is the number of stars collected on this level, `completed` is 0 or 1.
6. `PATH <r> <c>` -> `PATH <dist>` (BFS steps through non-wall cells) or `NOPATH`.
7. `NEAREST <k>` -> `NEAREST <n> <d1> <r1> <c1> ...` up to k reachable stars ordered by
   `(distance, row, col)`; unreachable stars are omitted.
8. `STATS` -> `STATS <level> <score> <tot_ticks> <tot_moves> <tot_blocked> <tot_stars>
   <stars_left> <avg_ticks>`; `avg_ticks = tot_ticks / level` using floor division.
9. `NEXT` -> `NEXT <level> <rows> <cols>` only after `WIN`; grows the grid by one row
   and one column (capped at 60), re-opens cells, keeps cumulative totals and score.
10. `QUIT` (or EOF) -> exit 0.

## Errors
`ERR ARGS` (wrong count / non-integer / illegal token), `ERR RANGE` (numeric or
coordinate out of bounds), `ERR TYPE` (unknown cell name), `ERR DIR` (unknown direction),
`ERR STATE` (command not legal in the current state, e.g. MOVE after WIN, NEXT before WIN,
any grid command before INIT), `ERR UNKNOWN` (unknown verb).

## Determinism
Only exact integer arithmetic. No clock, no randomness, no file or network access.
Tie-breaks are always ascending `(row, col)`.
