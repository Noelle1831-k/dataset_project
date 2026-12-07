# p460_data_converter — CLI contract

Line protocol: one command per stdin line, tokens separated by ASCII whitespace.
Blank lines are ignored. `QUIT` or EOF exits with status 0. Every malformed input
yields a single `ERR <CODE>` line on stdout and the process keeps running with
exit code 0. All integer math is exact; every value fits in a signed 32-bit range.

## Model

A dataset has a name, an output format (`csv|tsv|json|xml`), up to 8 typed
columns (`int|str|bool`), and up to 256 rows. A cell is either NULL or a
canonical token. `NULL` (uppercase) is the universal null marker.

Coercion (per column type):
- `int`: optional `-`, then 1..9 decimal digits, magnitude <= 1000000000.
  Canonical form drops leading zeros and never prints `-0`.
- `bool`: `0 1 true false` -> `0` or `1`.
- `str`: 1..16 chars from `[A-Za-z0-9_.:/-]`, and must not be `NULL`.

Limits: datasets 16, columns 8, rows 256, cells 16 chars, undo depth 16.
Names: 1..16 chars from `[a-z0-9_]`; column names reuse the same rule.
Each successful mutation pushes one store snapshot onto the undo stack.

## Commands and success output

| # | Command | Success line |
|---|---------|--------------|
| 1 | `DS <name> <fmt>` | `OK DS <name> <fmt>` |
| 2 | `COL <name> <col> <type>` | `OK COL <name> <col> <type> <ncols>` |
| 3 | `ROW <name> <v1> ... <vN>` | `OK ROW <name> <rowidx>` (0-based) |
| 4 | `SET <name> <row> <col> <value>` | `OK SET <name> <row> <col>` |
| 5 | `DELROW <name> <row>` | `OK DELROW <name> <row> <nrows>` |
| 6 | `CONV <name> <fmt> <cols>` | `OK CONV <name> <fmt> <ncols> <nrows> <bytes> <fnv>` |
| 7 | `SORT <name> <col> <asc\|desc>` | `OK SORT <name> <col> <order> <idx,...>` |
| 8 | `TOP <name> <col> <k> <asc\|desc>` | `OK TOP <name> <col> <k> <returned> <idx,...>` |
| 9 | `STAT <name>` | `OK STAT <name> <nrows> <ncols> <cells> <nulls> <intn> <sum> <mean> <median> <min> <max>` |
| 10 | `UNDO [k]` | `OK UNDO <applied> <remaining>` |

`cols` is `*` (all columns) or a comma list of existing column names.
Empty index lists render as `-`.

## Error codes

`SYNTAX` (unknown command / wrong arity / non-numeric index), `BAD_NAME`,
`BAD_FORMAT`, `BAD_TYPE`, `EXISTS`, `NO_DS`, `NO_COL`, `NO_ROW`, `EMPTY`
(row insert into a column-less dataset), `ARITY` (row value count != ncols),
`BAD_VALUE` (uncoercible cell), `DUP_COL`, `LIMIT`, `BAD_ARG` (order token,
column list, k), `NO_HISTORY` (undo with empty stack).

Error precedence: command -> arity -> argument validation in argument order ->
existence -> limits. `UNDO k` requires `0 <= k <= 1000000`; applying clamps to
the available depth; `k == 0` is a legal no-op.

## Conversion renderer

`celltext(type, value, fmt)`:
- NULL -> `` (csv/tsv/xml) or `null` (json); str -> raw token; int -> decimal.
- bool -> `true`/`false` for json+xml, `1`/`0` for csv/tsv.
- json wraps strings in `"`, csv/tsv/xml emit them bare.

Payload layout (ASCII only, so byte length == char length):
- csv: header names joined `,`, then each row's cells joined `,`, rows joined `;`,
  header and rows also joined with `;`. Null cell renders empty.
- tsv: same but field sep is a TAB and row sep is a newline.
- json: `{"columns":[n1,n2],"rows":[[c1,c2],[c3,c4]]}` with no spaces.
- xml: `<data cols="n1,n2"><row><n1>c1</n1><n2>c2</n2></row>...</data>`

Fingerprint: FNV-1a 32-bit over the payload bytes, printed as unsigned decimal
(`h = 2166136261`; for each byte `h ^= b; h = (h * 16777619) mod 2^32`).
`bytes` is `len(payload)`.

## Ordering

Value order: int/bool numeric, str lexicographic by byte. NULLs always sort last.
Primary direction follows `asc`/`desc`; tie-break is ascending original row index
(deterministic, stable). `TOP` does not mutate; `SORT` rewrites row order in place
and prints the pre-sort indices in their new positions.

## Statistics

`cells = nrows * ncols`. `intn`/`sum`/`min`/`max`/`mean`/`median` consider only
non-NULL cells of `int` columns. `mean` truncates toward zero (sign handled
explicitly), `median` sorts ascending and, for even counts, truncates
`(v[n/2-1] + v[n/2]) / 2` toward zero. Empty int population prints
`0 0 0 0 0`.
