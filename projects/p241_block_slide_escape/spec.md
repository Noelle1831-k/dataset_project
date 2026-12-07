# Block Slide Escape CLI

Pure stdin to stdout. Blank lines are ignored. `QUIT` or EOF exits with code 0.
Invalid input prints one `ERR <CODE>` line and never crashes.

Coordinates are zero-based row/column pairs. Cells are `EMPTY`, `BLOCK`, `PLAYER`,
`EXIT`, or `OUT`. `INIT` loads one of three fixed levels and clears undo history.

Commands:
- `INIT <level>` loads level 1..3.
- `BLOCK ADD <id> <r> <c> <w> <h>` adds an immutable rectangular obstacle.
- `BLOCK DEL <id>` removes an obstacle.
- `BLOCK MOVE <id> <U|D|L|R> <steps>` slides a block by exactly `steps` cells.
- `MOVE <U|D|L|R>` moves the player one cell; entering the exit escapes.
- `UNDO <n>` restores the state before the last `n` successful mutations.
- `STATE` prints the run summary; `STATE BLOCK <id>` or `STATE CELL <r> <c>` queries.
- `STATS` prints global counters and the floored mean of completed actions.
- `RANK [k]` prints up to `k` completed runs sorted by total actions, level, run id.

All arithmetic is integer. Reaching the exit records the run once. Undo restores
game counters but never removes historical records or global counters.
