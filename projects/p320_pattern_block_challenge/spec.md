# Pattern Block Challenge CLI

Deterministic grid-puzzle simulator. A board is a rectangle of `W x H` cells. Pieces
are scaled polyominoes; each placement must stay in bounds and may not overlap another
placed piece. All commands read from standard input, print one or more lines to
standard output, and exit with code `0`. Blank lines are ignored and `QUIT` ends input.

## Commands

- `INIT W H` clears all blocks and history, then creates a `W x H` board. Dimensions are 1..40.
- `ADD ID SHAPE SIZE` registers an unplaced block. Shapes are `SQ`, `LN`, `L`, `T`, `Z`; size is 1..5.
- `PLACE ID X Y ROT` moves or places a block; `X`/`Y` are the top-left origin and rotation is 0..3.
- `REMOVE ID` deletes a block, clearing its cells.
- `UNDO [N]` rolls back the last `N` successful `ADD`/`PLACE`/`REMOVE` actions (default 1).
- `QUERY BOARD` prints the board using `#` for covered and `.` for free cells.
- `QUERY PIECE ID` reports shape metadata and, when placed, origin, rotation and cell count.
- `QUERY FREE` reports free-cell count, 4-neighbour free components, and the largest component.
- `QUERY TOP K` ranks placed blocks by occupied cells descending, then block ID ascending.
- `QUERY HINT` searches every unplaced block, rotation and in-bounds origin for the placement
  covering the most new cells; ties use ID, X, Y, rotation ascending.
- `STATS` prints piece counts, covered/free cells, fill basis points and integer cell statistics.

## Output and errors

Successful mutations begin with `OK`; data queries begin with `BOARD`, `PIECE`, `FREE`,
`TOP`, `HINT` or `STATS`. Invalid requests print exactly `ERR CODE`, where `CODE` is one of
`CMD`, `ARGS`, `RANGE`, `SHAPE`, `ID`, `STATE`, `EXISTS`, `NOT_FOUND`, `BOUNDS`, `OVERLAP`,
`CAP`. Invalid commands never mutate state or create undo records. Arithmetic is integer-only:
fill uses basis points (`covered * 10000 / area`) and mean cells uses hundredths.
