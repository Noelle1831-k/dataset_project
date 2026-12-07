# Symbolic Sudoku Challenge

A line-oriented, deterministic Sudoku challenge engine. Symbols are digits `1` through `9`.
An `INIT` argument is exactly 81 characters: digits are givens and `.` or `0` is an empty cell.
Blank input lines are ignored. `QUIT` or EOF exits with status zero.

## Commands

- `INIT <puzzle>` replaces the board. Invalid length/characters yield `ERR BAD_PUZZLE`; duplicate givens yield `ERR INIT_CONFLICT`. Success: `INIT ok givens=G empties=E`.
- `SET <row> <col> <symbol>` places a symbol in a non-given cell, replacing an earlier user entry. Conflicts, givens and bad ranges are rejected.
- `CLEAR <row> <col>` removes a non-given filled cell.
- `UNDO [k]` restores the previous values of up to `k` successful mutations (default 1).
- `HINT` solves the current grid deterministically, then fills the empty cell with the fewest candidates (row-major tie-break). A hint is undoable.
- `CHECK` reports `ok complete`, `incomplete` with empty/conflict counts, or `invalid`.
- `STATS` reports board, activity and integer difficulty/progress metrics.

All coordinates are one-based. Invalid commands never crash: they print one `ERR <CODE>` line.
