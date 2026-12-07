# Color Swap Challenge CLI

Pure stdin/stdout deterministic match-three simulation. Blank lines are ignored.
Unknown or malformed commands print `ERR <CODE>` and never change state. `QUIT`
or end of input exits with status 0. All arithmetic is integer arithmetic.

## Board and state
`INIT <w> <h> <colors> <seed> <moves> <target>` creates a board. Width and height
are 3..10, colors 3..6, seed 0..999999, moves 1..100, target 1..1000. The initial
board is filled by an exact LCG (`seed = (seed * 73 + 41) % 1000003`, color is
`seed % colors`) and immediate horizontal/vertical triplets are nudged forward.
A successful swap spends one move. Cascades collapse columns downward and refill
from the top with the same LCG. Score for a cascade step is `count * 100 * chain`.
The game is WON once cleared blocks reach target; it is GAME_OVER when moves reach
zero without reaching target. SWAP and SET are only legal while READY.

## Commands
- `SWAP <r1> <c1> <r2> <c2>` swaps orthogonal neighbors with different colors. The
  move is accepted only when it creates at least one match. Output is
  `OK SWAP <removed> <gained> <chain> <score> <moves> <status>`.
- `SET <r> <c> <color>` directly paints a cell without spending a move. It is a
  deterministic authoring/power-up operation and does not auto-resolve matches.
  Output is `OK SET <r> <c> <color>`.
- `UNDO` restores the state before the latest accepted SWAP or SET. Output is
  `OK UNDO <score> <moves> <status>`.
- `STATE` prints a state header followed by one `ROW` line per board row.
- `SCAN` enumerates every legal swap, ranks candidates by immediate matched cells
  (descending), then row1, column1, row2, column2 (ascending). Output is
  `SCAN <count> <r1> <c1> <r2> <c2> <matched>`; an empty result uses `-1` coordinates.
- `STATS` prints aggregate counters, all color frequencies, and the top color
  (frequency descending, color ascending).
- `QUIT` exits.

## Errors
`NOT_INITIALIZED`, `BAD_ARGS`, `BAD_INIT`, `OUT_OF_BOUNDS`, `BAD_COLOR`,
`SAME_COLOR`, `NOT_ADJACENT`, `NO_MATCH`, `GAME_OVER`, `WON`, `NO_UNDO`,
`UNKNOWN_CMD`.
