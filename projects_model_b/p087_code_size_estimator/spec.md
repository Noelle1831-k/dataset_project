# Code Size Estimator (Model-B)

A stdin/stdout line engine that tracks source modules and estimates project scale from
line counts. State is in memory only; blank lines are ignored and EXIT, QUIT, or EOF ends
the process with status 0.

## Records

Each module has `id` (1-16 alphanumeric/underscore/hyphen characters), `lang`, `loc`,
`comments`, `blanks`, and `deps`. Numeric fields are integers in 0..1000000.
`total = loc + comments + blanks`; `density = floor(loc * 10000 / total)` or 0 when total
is 0. Size status is EMPTY when loc is 0, SMALL through 500, MEDIUM through 2000, and
LARGE above 2000. Languages are C, CPP, PY, JS, GO, RS, JAVA, TS, or OTHER.

## Commands

- `REGISTER id=<id> lang=<lang> loc=<n> comments=<n> blanks=<n> deps=<n>`
  prints `OK REGISTER id=<id> total=<n> status=<status> density=<basis-points>`.
- `UPDATE id=<id> field=<loc|comments|blanks|deps> value=<n>`
  prints `OK UPDATE id=<id> field=<field> value=<n> status=<status>`.
- `REMOVE id=<id>` prints `OK REMOVE id=<id> remaining=<count>`.
- `ROLLBACK steps=<n>` restores up to n prior mutations, newest first, and prints
  `OK ROLLBACK applied=<n> journal=<remaining>`. It is an error when no history exists.
- `FILTER` accepts optional `lang`, `min_loc`, `max_loc`, `sort` (loc,total,density,deps,id),
  `order` (asc,desc), and `limit` (0..50). Defaults are ANY, 0, 1000000, loc, desc, 5.
  It prints `RESULT count=<matches> shown=<rows>` and then at most limit `ROW` lines.
- `REPORT` prints SUMMARY, TYPES, MEDIAN, P90, and TOP lines over all modules.
- `EXIT`/`QUIT` stops; an unknown command prints `ERR COMMAND`.

All arguments are `key=value` with unique known keys. Bad syntax prints `ERR SYNTAX`;
type/unknown/duplicate keys print `ERR ARG`; numeric bounds print `ERR RANGE`; duplicate
id prints `ERR EXISTS`; missing id prints `ERR NOTFOUND`; empty rollback prints `ERR EMPTY`.
Ranking ties are broken by ascending id regardless of primary order. Median is the lower
middle for an odd count and floor-average of the middle pair for an even count. P90 uses
the nearest-rank index `ceil(0.90*n)-1`.
