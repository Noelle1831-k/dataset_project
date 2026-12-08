# Photo Background Eraser (Model B)

Deterministic stdin/stdout editor for symbolic photo masks. Blank lines are ignored and
`EXIT`/`QUIT`/EOF end the process with status 0. Every malformed or rejected request
prints `ERR <CODE>` and leaves state unchanged.

## Model
An image has an integer id, `width x height` mask cells, a base background colour and a
current background colour. A mask cell is either erased (transparent) or kept. Rectangles
are half-open slices `[x, x+w) x [y, y+h)`, with `1 <= w,h` and strict in-bounds checks.
States are derived from coverage: `untouched` (0), `editing` (1..9999 bp), `ready` (10000 bp).
Coverage is exact integer basis points, `floor(erased * 10000 / area)`.

## Commands
- `CREATE id=<id> w=<n> h=<n> bg=<RRGGBB>` (max side 1000, max area 1000000)
- `ERASE id=<id> x=<n> y=<n> w=<n> h=<n>` mark the rectangle transparent
- `RESTORE id=<id> x=<n> y=<n> w=<n> h=<n>` mark the rectangle kept
- `REPLACE id=<id> bg=<RRGGBB>` change background; requires coverage >= 2500 bp
- `ROLLBACK id=<id> steps=<n>` undo the last n successful mutations (1..revision)
- `INSPECT id=<id>` show state, coverage, revision, and area statistics
- `LEADERBOARD metric=coverage|erased|id top=<n> state=all|untouched|editing|ready`
- `EXIT` / `QUIT`

`LEADERBOARD` defaults are `metric=coverage`, `top=5`, `state=all`. Coverage ordering is
coverage descending, erased descending, id ascending; erased ordering uses erased
descending, coverage descending, id ascending; id ordering is ascending. Missing image is
`NOT_FOUND`; duplicate create is `DUPLICATE_ID`; bad geometry is `OUT_OF_BOUNDS`;
replacement below threshold is `LOW_COVERAGE`; invalid rollback length is `ROLLBACK_RANGE`;
argument/type/syntax failures are `BAD_ARG`/`BAD_SYNTAX`.

## Output
All successful lines start with `OK`; leaderboard rows start with `ROW`. Journal area
statistics cover rectangle ERASE/RESTORE entries only: `area_mean` is floor average and
`area_median` uses the lower/upper average for even counts.
