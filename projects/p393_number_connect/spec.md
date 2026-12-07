# Number Connect Engine Specification

A deterministic stdin-to-stdout puzzle engine. The board is a grid of editable
number cells. A path starts at a cell containing `1`, then extends orthogonally
through consecutive values `2, 3, ...` up to the target sequence length.
Coordinates are 1-based. Blank lines are ignored; `QUIT` or EOF exits with 0.

## Commands

- `INIT <rows> <cols> <target>` - reset board, path, history and counters.
  `1 <= rows, cols <= 20`, `1 <= target <= rows * cols`.
- `SET <r> <c> <value>` - place/overwrite a cell, or delete it when value is 0.
  Values are in `1..target`; deleting an empty cell is an error.
- `STEP <r> <c>` - extend the path. The first cell must contain 1; later cells
  must be orthogonally adjacent and equal to the previous path value plus one.
- `UNDO` - reverse the latest successful SET or STEP operation.
- `QUERY <r1> <c1> <r2> <c2>` - inclusive rectangle scan; corners are normalized.
  Prints `QUERY <count> <sum> <min> <max>` (`min`/`max` are 0 when empty).
- `TOP <k>` - rank legal next cells by look-ahead mobility descending, centre
  distance ascending, row ascending, then column ascending. Prints a `TOP`
  header and one `CAND` line per candidate.
- `STATS` - print board dimensions, target, occupied count, path length,
  successful step count, undo count, score, completion flag, and floored mean
  occupied value.

Scoring is exact integer arithmetic: `100 * path_len + sum(path values)`,
plus `1000` when the path reaches the target length.

## Error protocol

Malformed tokens or argument counts print `ERR BAD_ARGS`. Domain errors print
`ERR NO_INIT`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR IN_PATH`, `ERR PATH_FULL`,
`ERR COMPLETE`, `ERR INVALID_MOVE`, `ERR HISTORY_EMPTY`, `ERR HISTORY_FULL`, or
`ERR UNKNOWN`.
Every error still exits with status 0 and leaves state unchanged.
