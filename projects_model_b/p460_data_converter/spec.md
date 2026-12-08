# p460_data_converter — Model B specification

## Protocol
One command per line on stdin. Commands are case-insensitive; identifiers are case-sensitive.
Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminate with status 0. Every invalid input
prints exactly one `ERR <CODE>` line and processing continues. Successful mutations are undoable.

## Data model
A dataset has an identifier, a storage format (`csv`, `json`, `xml`), an ordered schema of
1–8 columns, and up to 200 typed rows. Column declarations are `name:type`, where type is
`int`, `str`, or `bool`. Identifiers use ASCII letters, digits, `_`, or `-` (1–16 chars).

Canonical cells: integers are base-10 without leading zeroes; booleans are `true`/`false`;
strings may contain letters, digits, `_`, `.`, `:`, `/`, and `-` (1–32 chars). APPEND values
are separated by `|`.

## Commands
- `DEFINE <id> <format> <col:type,...>` — create an empty dataset.
- `APPEND <id> <v1|v2|...>` — validate and append one canonical row.
- `CONVERT <src> <new-id> <format> <src-col:type,...>` — project columns and coerce types
  into a newly registered dataset. The operation is atomic.
- `FILTER <id> <col> <op> <value>` — scan rows; `op` is `eq`, `ne`, `lt`, `le`, `gt`, `ge`.
  Ordering comparisons require an integer column. Matching rows print as `ROW` lines.
- `RANK <id> <col> <k>` — top-k integer ranking, value descending then row index ascending.
- `REPORT <id> <col>` — integer rollup: count, sum, min, max, truncated mean, lower median,
  and nearest-rank p90.
- `ROLLBACK <n>` — undo the most recent `n` mutations (or all available) via the journal.

## Exact success forms
```
OK DEFINE id=<id> format=<fmt> cols=<n>
OK APPEND id=<id> rows=<n>
OK CONVERT id=<id> source=<src> format=<fmt> rows=<n> cols=<n>
ROW row=<i> data=<joined-values>
OK FILTER id=<id> col=<col> matched=<n>
RANK pos=<p> row=<i> value=<v>
OK RANK id=<id> col=<col> shown=<n>
STAT id=<id> col=<col> count=<n> sum=<s> min=<lo> max=<hi> mean=<m> median=<md> p90=<p>
OK ROLLBACK steps=<n> restored=<u> datasets=<d>
```

## Error codes
`SYNTAX`, `ARG`, `NOT_FOUND`, `EXISTS`, `TYPE`, `LIMIT`, `EMPTY`. All errors leave state
unchanged and the process exit code remains 0.
