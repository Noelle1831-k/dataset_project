# Photo Puzzle Solver — line protocol

One command per line; blank lines ignored. `EXIT`/`QUIT`/EOF end with status 0.
All bad input prints one `ERR <CODE>` line and the session continues.

- `REGISTER id=<name> slot=<1..999> rot=<0..3> cat=<name>`
  Adds a loose piece with target slot/quarter-turn and category.
- `PLACE id=<name> slot=<1..999> rot=<0..3>`
  Places or moves a piece; a slot held by another piece is `ERR OCCUPIED`.
- `ROTATE id=<name> by=<1..3>` rotates clockwise by quarter turns.
- `HINT id=<name>` increments hint count and reveals target slot/rotation.
- `INSPECT` prints an aggregate summary.
  `INSPECT id=<name>` prints one piece.
  `INSPECT cat=<name> state=<pending|placed|solved|aligned|twisted|misplaced|any>` filters.
- `LEADERBOARD n=<1..100>` ranks categories by score, solved count, then name.
- `ROLLBACK n=<1..100>` restores state before the last n mutations.

Fit is `120` for the target slot plus `80` for target rotation. A piece's score is
`max(0, fit - 10*hints)`. Category completion is `floor(solved*10000/pieces)`.
