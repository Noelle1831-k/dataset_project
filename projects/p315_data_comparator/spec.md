# Data Comparator — line protocol specification

Each stdin line is one command. Commands are case-insensitive, blank lines are
ignored, and `QUIT` or EOF ends the run with exit code 0. Every failure prints
`ERR <CODE>` on stdout and the engine keeps running. All arithmetic is exact
integer arithmetic on values in `[-1000000, 1000000]`.

## Commands

* `CREATE <set> <cols>` — create a data set with `1..12` integer columns.
  Replies `OK CREATE <set> cols=<n>`. Codes: `ARGS`, `RANGE`, `DUP`, `LIMIT`.
* `ADD <set> <row> <v1> ... <vcols>` — insert a row (`row` is `1..1000000`).
  Replies `OK ADD <set> row=<r>`. Codes: `ARGS`, `NOENT`, `ARITY`, `DUPROW`,
  `RANGE`, `LIMIT`.
* `SET <set> <row> <col> <val>` — overwrite one cell.
  Replies `OK SET <set> row=<r> col=<c> val=<v>`. Codes: `ARGS`, `NOENT`,
  `NOROW`, `RANGE`.
* `DEL <set> <row>` — delete a row. Replies `OK DEL <set> row=<r>`.
  Codes: `ARGS`, `NOENT`, `NOROW`.
* `UNDO [n]` — roll back `n` (default 1, `1..100`) recorded mutations.
  Replies `OK UNDO n=<n> depth=<remaining>`. Codes: `ARGS`, `RANGE`, `EMPTY`.
* `COMPARE <a> <b>` — compare common rows column by column.
  Replies `CMP ...` summary, one `COL <i> diffs=<d> delta=<s> max=<m>` line for
  every column that has differences, then `END`. Codes: `ARGS`, `NOENT`, `COLS`.
* `DIFFS <a> <b> <col>` — list differing rows of one column in ascending row id.
  Replies `DIFFS <a> <b> col=<c> n=<n> delta=<s>`, then `D row=<r> d=<d> a=<x>
  b=<y>` lines, then `END`. Codes: `ARGS`, `NOENT`, `RANGE`.
* `RANK <a> <b> <col> <k>` — top `k` rows by absolute delta, ties by row id.
  Replies `RANK col=<c> k=<k> n=<n>`, then `R row=<r> d=<d> a=<x> b=<y>`, `END`.
  Codes: `ARGS`, `NOENT`, `RANGE`.
* `STATS <set>` — aggregate statistics of one data set.
  Replies `STATS <set> rows=<r> cols=<c> cells=<n> sum=<s> mean=<m> min=<mn>
  max=<mx> distinct=<d>`. `mean` is integer division truncated toward zero.
  Codes: `ARGS`, `NOENT`.
* `DUMP <set>` — dump rows in ascending row id.
  Replies `DUMP <set> rows=<r>`, `ROW <r> <v1> ...`, `END`. Codes: `ARGS`, `NOENT`.

## Limits

`<= 20` data sets, `<= 200` rows per set, `<= 12` columns, history depth `<= 150`.
