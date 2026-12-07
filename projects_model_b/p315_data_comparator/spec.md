# Data Comparator (Model B)

Pure stdin/stdout line protocol. Every valid command returns `OK`/data lines; every
invalid command returns exactly one `ERR <CODE>` line and the process stays alive.
Blank lines are ignored. `EXIT`, `QUIT` or EOF terminates with status 0.

Datasets have a stable id (`[A-Za-z0-9_]`, 1..24 chars), 1..8 integer columns, and
named rows. Cell values are signed 64-bit integers in `[-1000000000, 1000000000]`.

## Commands
- `REGISTER <ds> <cols>` creates a dataset. Duplicate: `ERR EXISTS`.
- `UPSERT <ds> <row> <v1,...,vn>` inserts or replaces a row. Results `NEW`,
  `UPDATE` or `SAME`; changed rows enter the journal.
- `REMOVE <ds> <row>` removes and journals a row.
- `ROLLBACK <ds> <steps>` restores up to N earlier mutations of that dataset.
- `COMPARE <left> <right>` aligns row ids, reports common/only counts, cell
  differences and per-column absolute deltas.
- `FILTER <ds> <col> <LT|LE|EQ|NE|GE|GT> <value>` prints matching rows in row-id
  order (column numbers are 1-based).
- `REPORT <ds>` prints per-column min, max, scaled mean/median, MAD and outliers.

## Errors
`ARGS`, `CMD`, `ID`, `RANGE`, `EXISTS`, `NO_DATASET`, `NO_ROW`, `SHAPE`, `VALUE`,
`OP`, `EMPTY`. Error order is specified by the reference implementation and
covered by the oracle suite. All statistics use integer floor division by an
explicit sign-safe helper; no floating point is used.
