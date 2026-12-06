# Photo Puzzle Solver

A deterministic stdin/stdout line-protocol engine. Every puzzle is a rows x cols grid whose
pieces are numbered `0 .. n-1`; piece `p` belongs in slot `p` with rotation `0`.

## Commands

- `ADD <id> <category> <rows> <cols> <seed>` creates a puzzle. Rows and columns are 1..8 with
  at most 36 pieces. The seed is 0..1000000. A deterministic LCG (`48271`, modulus
  `2147483647`) shuffles the pieces and assigns rotations. Output: `ADD <id> <pieces> <pct>`.
- `SWAP <id> <slotA> <slotB>` swaps the two pieces, recording one undo action. Output: `SWAP <id> <pct>`.
- `ROTATE <id> <slot> <degrees>` rotates the piece in that slot by 90, 180 or 270 degrees.
  Only improvements or canonical turns are applied. Output: `ROTATE <id> <pct>`.
- `HINT <id>` finds the best immediate rotation or swap. Output is
  `HINT ROTATE <slot> <gain>`, `HINT SWAP <a> <b> <gain>`, or `HINT NONE`.
- `SOLVE <id>` greedily removes every rotation, then fixes slots left-to-right by swapping the
  wanted piece into place. Every action is undoable. Output: `SOLVE <id> <moves> <pct>`.
- `UNDO <id> <steps>` reverses exactly that many recorded actions, rejecting an overlong rollback.
  Output: `UNDO <id> <steps> <pct>`.
- `LIST <category> [k]` ranks puzzles in a category (`*` means all categories). Ordering is
  percentage descending, then fixed pieces descending, then id ascending. Output starts with
  `LIST <category> <shown>`, followed by `ITEM <rank> <id> <pct> <fixed> <n>`.
- `STATS` reports global aggregate statistics as
  `STATS <puzzles> <categories> <pieces> <solved> <mean_pct> <median_pct>`.

`QUIT`, end of input and blank lines terminate/are ignored. Invalid input produces
`ERR <CODE>` and never changes state. Exit code is always zero.

## Scoring

A target piece with zero rotation earns 100 points, a target piece with any rotation earns 60,
and every other slot earns 0. Percentage is `(points * 100) // (n * 100)` using non-negative
floor division. A puzzle is solved when its percentage is 100.
