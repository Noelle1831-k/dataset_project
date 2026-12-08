# Slide Maze Challenge — Model-B CLI Contract

Deterministic stdin/stdout simulation of a sliding-tile maze. One command per
non-blank input line. Blank lines are ignored. EOF, `EXIT`, and `QUIT` terminate
with exit code 0. Invalid input prints one `ERR <CODE>` line and processing
continues with exit code 0.

## Coordinates and atoms

Cells are `x:y`, with `x` in `0..w-1` and `y` in `0..h-1`. Coordinate lists are
comma-separated atoms (`walls=3:1,3:2`). Integer fields contain ASCII digits
only; all ranges are checked. An unknown command is `ERR COMMAND`; a malformed
key/value token is `ERR SYNTAX`; a missing or out-of-range value is `ERR ARG`;
violated domain invariants are `ERR DOMAIN`; impossible actions are
`ERR STATE`, `ERR BLOCKED`, or `ERR EMPTY`.

## Commands

### `INIT id=<id> w=<w> h=<h> start=<x:y> exit=<x:y> [walls=...] [traps=...] [stars=...]`

Starts a fresh run and clears the undo journal. Width and height are `2..12`.
Start and exit must be distinct, and start/exit cannot be a wall or trap. Walls
and traps may not overlap, stars may not overlap walls, traps, start, or exit,
and no list may contain duplicates. The start cell is automatically visited.
Output:

`INIT id=<id> w=<w> h=<h> start=<x:y> exit=<x:y> stars=<n> status=ACTIVE`

### `MOVE dir=<U|D|L|R>`

Slides one cell at a time in the chosen direction until the next cell is a wall
or outside the board. Every entered cell increments `ticks`; a successful move
increments `moves` once. An uncollected star is collected and removed. An exit
cell ends the run as `CLEARED`; a trap cell ends it as `TRAPPED` (both stop the
slide immediately). A zero-distance move changes nothing and returns
`ERR BLOCKED`. Movements from a terminal run return `ERR STATE`. Output:

`MOVE dir=<D> steps=<n> ticks=<n> pos=<x:y> stars=<n>/<n> status=<STATUS>`

### `UNDO [steps=<n>]`

Restores the most recent successful slide snapshots, default one and maximum
50. If fewer than requested exist, all available are restored; an empty journal
returns `ERR EMPTY`. Undoing a finalized clear removes its leaderboard record.
Output:

`UNDO requested=<n> restored=<n> ticks=<n> status=<STATUS>`

### `STATUS`

`STATE id=<id> status=<STATUS> pos=<x:y> exit=<x:y> ticks=<n> moves=<n> stars=<n>/<n> undo=<n> score=<n>`

### `SCORE`

`SCORE id=<id> status=<STATUS> score=<n> base=<n> efficiency=<n> completion=<n> penalty=<n>`

Score uses exact integers: `base = 100 * collected stars`,
`efficiency = max(0, 300 - 4 * ticks)`, `completion = 200` only when cleared,
and `penalty = 150` only when trapped. Final score is
`max(0, base + efficiency + completion - penalty)`.

### `LEADERBOARD [top=<n>] [min=<n>] [max=<n>]`

Reports finalized clear runs. `top` defaults to 5 and is in `1..20`; `min` and
`max` are non-negative score filters with `min <= max`. Ordering is score
descending, then ticks ascending, level id ascending, then run number
ascending. Output the header
`LEADERBOARD results=<n> mean=<n> median=<n> p90=<n>`, using floor integer
statistics over the visible rows, then one row per entry:

`<rank> id=<id> score=<n> ticks=<n> moves=<n> stars=<n>`

### `EXIT` / `QUIT`

No arguments; prints `BYE` and terminates. `EXIT extra=1` is `ERR ARG` and does
not terminate.
