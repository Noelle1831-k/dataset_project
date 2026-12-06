# Puzzle Path Finder CLI

A deterministic stdin-to-stdout puzzle engine. Coordinates are 1-based. Blank
lines are ignored. `QUIT` or end-of-file exits with status 0. Every invalid
command prints one `ERR <CODE>` line and leaves state unchanged.

## Commands

- `INIT w h sx sy gx gy [wx wy ...]` creates a rectangular grid. The final
  coordinate pairs are walls. Dimensions must be 1..40, all coordinates must
  lie inside the grid, start and goal must differ, and wall pairs must be
  distinct and cannot cover start or goal.
- `PLACE x y DIR` puts an arrow (`U`, `D`, `L`, `R`) on an empty cell. The
  starting cell may hold an arrow; the goal and walls may not. Replacing an
  arrow requires `ROTATE`.
- `ROTATE x y` turns an existing arrow 90 degrees clockwise (`U->R->D->L->U`).
- `STEP` follows the arrow under the token exactly one cell. Walls and grid
  edges block movement and produce `ERR BLOCKED`; reaching the goal sets the
  winning flag.
- `UNDO` reverts the most recent successful placement, rotation, or step.
- `EVAL` reports the arrow-chain reachability from the start, the current
  token status, the BFS-optimal number of arrows, and a deterministic score.
- `STATS` reports monotonic session counters plus current level measurements.

## Error codes

`NO_INIT`, `BAD_ARGS`, `BAD_NUM`, `RANGE`, `SAME_POINT`, `DUP_WALL`,
`OCCUPIED`, `NO_ARROW`, `BLOCKED`, `ALREADY_WON`, `NO_HISTORY`, `UNKNOWN`.

## Evaluation

`optimal` is the shortest grid distance from start to goal avoiding walls;
because one arrow is needed on every traversed cell before the goal, it is also
the minimum arrow count. A won run scores
`max(0, 1000 - 40*max(0, arrows-optimal) - 5*moves)`; unfinished runs score 0.
Arrow-chain reachability follows arrows from the start, stopping successfully
at the goal and failing on a missing arrow, a wall/edge, or a cycle.
