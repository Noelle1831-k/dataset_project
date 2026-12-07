# Layout Designer — deterministic grid layout CLI

## Protocol
One command per non-blank stdin line. Tokens are whitespace separated. Commands and
`key=value` pairs are case-sensitive; unknown commands, keys, or malformed tokens emit
`ERR SYNTAX`. `EOF`, `EXIT`, and `QUIT` terminate with status 0. Invalid input never
terminates the process: it emits one error line and processing continues.

Identifiers match `[A-Za-z0-9_-]{1,32}`. Integer fields match `-?[0-9]{1,6}`. Canvas is
`1000 x 1000`; an element may extend past the canvas but x, y are in `0..9999` and w, h
in `1..9999`. Element kinds are `box`, `text`, and `image`; layer is in `0..99`.

## Commands
- `REGISTER id=<id> kind=<kind> x=<n> y=<n> w=<n> h=<n> layer=<n>`
  Creates an element and prints `OK REGISTER id=<id>`. Duplicate ids: `ERR ID_EXISTS`.
- `UPDATE id=<id> [x=..] [y=..] [w=..] [h=..] [layer=..] [kind=..]`
  Applies at least one supplied field to an existing element and prints
  `OK UPDATE id=<id>`. Missing id: `ERR NOT_FOUND`.
- `REMOVE id=<id>` removes an element and prints `OK REMOVE id=<id>`.
- `ALIGN target=<all|kind:KIND|id:ID> axis=<left|right|top|bottom> mode=<min|max|mean>`
  Moves selected elements so their chosen edge shares a deterministic value. `mean`
  uses non-negative floor division. Prints
  `OK ALIGN target=.. axis=.. mode=.. moved=<n> value=<v>`.
- `FILTER [kind=<kind>|kind=all] [minw=..] [maxw=..] [minarea=..] [maxarea=..] [sort=<id|x|y|area|layer>] [top=<n>]`
  Applies inclusive bounds, sorts ascending with id as final tie-breaker, then prints
  one `ROW ...` line per element followed by `COUNT n=<n>`.
- `ROLLBACK steps=<n>` restores the snapshot from n mutations ago and prints
  `OK ROLLBACK steps=<n> count=<n>`. Impossible depth: `ERR RANGE`.
- `REPORT id=<id>` prints `REPORT id=.. area=.. perimeter=..`; `REPORT scope=all`
  prints count, total area, mean, median, p90, bounding box, overlapping pair count,
  and occupancy basis points.

## Canonical element row
`ROW id=<id> kind=<kind> x=<n> y=<n> w=<n> h=<n> layer=<n> area=<n>`
Everything is integer arithmetic; no floating point is used.
