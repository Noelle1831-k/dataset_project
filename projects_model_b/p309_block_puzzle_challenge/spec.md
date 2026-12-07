# Block Puzzle Challenge (Model-B CLI)

## Protocol
The engine reads commands from stdin, one per line, and writes one or more result
lines to stdout. Blank lines are ignored. `EXIT`, `QUIT`, or EOF ends the process
with status 0. All arithmetic is integer arithmetic. Invalid input produces one
`ERR <CODE>` line and processing continues; it never aborts the process.

Commands use `KEY=VALUE` tokens separated by whitespace. Keys are lower-case,
values contain no whitespace. Unknown keys, duplicate keys, missing required
keys and malformed tokens are rejected. Keys for a command are validated before
domain state is touched.

## Commands
* `INIT level=<1..5> [target=<1..60>]` starts a new run. The default target is
  `5 + 5*level` cleared lines. An unfinished active run becomes `abandoned`.
  Output: `OK run=<id> level=<n> target=<n> hand=<A>,<B>,<C>`.
* `PLACE slot=<0..2> row=<0..7> col=<0..7>` places the selected hand block so
  that its top-left cell is at `(row,col)`. Cells must be in-bounds and empty.
  Base score is two points per cell. Every completed row or column is cleared;
  clearing adds `5*c*(c+1)` where `c` is the number of cleared lines. A clear
  increments the combo, otherwise combo resets to zero. A replacement shape is
  appended deterministically. Output:
  `OK run=<id> move=<n> slot=<n> shape=<S> cells=<n> lines=<n> score=<n> status=<s>`.
* `UNDO [count=<1..5>]` restores placement checkpoints, newest first. It cannot
  undo `INIT`. Output: `OK undo=<n> run=<id> move=<n> score=<n> lines=<n> status=<s>`.
* `STATE [run=<id>]` shows the selected or active run, a three-slot hand line,
  eight row lines, and a board footer. Rows use `#` for occupied cells.
* `QUERY [level=<1..5>] [status=<active|complete|stuck|abandoned>]
  [min_score=<n>] [sort=<id|score|level|lines|status>] [order=<asc|desc>]
  [limit=<1..50>]` filters and orders runs. Primary ordering uses the selected
  field; ties always use ascending run id. Output is zero or more `RUN` lines and
  `END count=<filtered> total=<all-runs>`.
* `STATS [level=<1..5>] [limit=<1..10>]` computes run-score rollups and a
  finished-run leaderboard. Mean and median are floor-valued. The p90 uses the
  nearest-rank method. Outliers are scores strictly greater than twice the mean.
  Output is `STATS ...`, optional `OUTLIER` lines, zero or more `TOP` lines, and
  `END top=<n>`.
* `EXIT` exits. `QUIT` is an accepted alias.

## Status and error codes
Statuses are `active`, `complete`, `stuck`, `abandoned`. Errors are one-line
`ERR` records using these stable codes: `BAD_SYNTAX`, `BAD_ARG`, `BAD_VALUE`,
`UNKNOWN_COMMAND`, `NO_ACTIVE`, `RUN_NOT_FOUND`, `GAME_OVER`, `BOUNDS`,
`OCCUPIED`, `UNDO_EMPTY`, `BAD_FILTER`.

## Shapes and deterministic hand
Shapes are A (1x4), B (2x2), C (T), D (L), E (zig), F (1x2). For run `r` and
level `l`, the initial pool cursor is `(7*r + 3*l) % 6`; the three hand shapes
are consecutive pool entries. Replacements continue the same modular sequence.
No clock, random source, network, or external file is used.
