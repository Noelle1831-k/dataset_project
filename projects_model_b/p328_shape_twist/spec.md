# Shape Twist CLI Specification

The engine fits oriented puzzle pieces onto a deterministic silhouette grid.
Input is a line protocol: one command per line, blank lines ignored, and
`EXIT`, `QUIT`, or EOF terminates with status 0. Every rejection prints
`ERR <CODE>` and leaves the state unchanged.

## Commands

- `INIT rows=<1..12> cols=<1..12> mask=<row>/<row>/...` resets the board.
  Each mask row has exactly `cols` characters from `0`/`1`; at least one target
  cell is required. Reply: `OK INIT rows=R cols=C target=T`.
- `PLACE id=<ID> kind=<S|T|C> x=<X> y=<Y> [rot=<0..3>] [flip=<0|1>]`
  inserts a non-overlapping piece. IDs are 1-12 uppercase letters, digits or
  underscores. Reply: `OK PLACE id=... cells=N used=U turn=T`.
- `TWIST id=<ID> [rot=<0..3>] [flip=<0|1>]` changes at least one orientation
  field while keeping the anchor; bounds and collisions are rechecked.
  Reply: `OK TWIST id=... rot=R flip=F cells=N used=U turn=T`.
- `REMOVE id=<ID>` deletes a piece. Reply:
  `OK REMOVE id=... freed=N placed=P turn=T`.
- `EVAL` computes exact integer fit metrics. Reply:
  `OK EVAL score=S covered=C target=T overshoot=O missing=M placed=P solved=B`.
- `UNDO [steps=<1..1000>]` rolls back the newest snapshots, clamping to the
  available history. Reply: `OK UNDO applied=A turn=T placed=P`.
- `STATE` prints aggregate state followed by `SHAPE` lines sorted by ID.
- `EXIT` / `QUIT` stop only when no extra argument is present.

## Shapes and scoring

Pieces are built in a square bounding box: `S` is a 2x2 square, `T` is the
three-cell lower-left triangle in a 2x2 box, and `C` is a five-cell diamond in
a 3x3 box. Flip mirrors horizontally, then clockwise rotations are applied.
Cells must remain inside the board.

Let target cells be `T`, covered silhouette cells `C`, occupied cells outside
the silhouette `O`, and missing silhouette cells `M`. With
`raw = 1000*C - 600*O - 200*M`, the score is `0` when raw is non-positive, else
`min(1000, raw // T)`. Solved means `C == T`, `O == 0`, and `M == 0`.
