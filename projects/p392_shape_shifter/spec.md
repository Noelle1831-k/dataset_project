# Shape Shifter CLI

A deterministic stdin/stdout puzzle engine. The board is a `W x H` grid and the
target is a binary mask of `W*H` characters. Pieces use square (`S`), triangle
(`T`) and diamond-circle (`C`) geometry. All arithmetic is integer-only.

## Commands

- `INIT <W> <H> <MASK>` - reset board, target, pieces and history. `1 <= W,H <= 12`;
  mask length is exactly `W*H` and contains only `0`/`1`.
- `ADD <ID> <TYPE> <SIZE>` - add an unplaced piece. ID is `1..999`, TYPE is
  `S|T|C`, SIZE is `1..4`, at most 50 pieces.
- `PLACE <ID> <X> <Y>` - place or move an existing piece at its current rotation.
- `ROTATE <ID>` - rotate a piece by 90 degrees (cycle of four orientations).
- `REMOVE <ID>` - delete a piece from the inventory/board.
- `UNDO [N]` - restore snapshots for the last `N` successful mutations (default 1).
- `STATE` - print board rows and the sorted piece listing.
- `STATS` - print integer coverage metrics and the ranked top-five pieces.
- `QUIT` or EOF - exit with status 0.

Blank lines are ignored. Every invalid command prints one canonical
`ERR <CODE>` line and execution continues with exit code 0.

## Geometry and scoring

Placement coordinates are the top-left corner of the piece bounding box.
Rotations act inside the `SIZE x SIZE` box. A placement must be completely
inside the board and may not overlap another placed piece. A command that
fails validation leaves the state unchanged. `PLACE` reports the number of
piece cells lying on target cells.

`covered` is the number of target cells covered by pieces, `off` is the number
of occupied cells outside the target, and `completion_bps` is
`covered * 10000 // target`. The score is `covered*100 - off*30 + placed*5`.
Piece contribution in the ranking is `target_cells*10 - off_cells*3`; ties are
broken by ascending piece ID.

## Error codes

`ERR SYNTAX` wrong token count; `ERR ARG` bad numeric/type/mask value;
`ERR UNKNOWN` unknown command; `ERR STATE` command needs an initialized board;
`ERR DUPLICATE` ID already exists; `ERR MISSING` ID not found;
`ERR LIMIT` piece capacity reached; `ERR BOUNDS` geometry leaves the board;
`ERR COLLISION` geometry overlaps another piece; `ERR UNDO_EMPTY` no matching
snapshot.
