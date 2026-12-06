# Data Explorer — CLI Specification

Headless, deterministic dataset explorer. Reads a line protocol from stdin
(one command per line, blank lines ignored, `QUIT` or EOF exits 0) and writes
one result line per input command.

## Names and integers
* Table / column names: 1..15 chars of `A-Z a-z 0-9 _`, case sensitive.
* All numeric data is a signed base-10 integer in `[-1000000000, 1000000000]`.
* Integers are parsed strictly (`+`/`-` sign then ascii digits only, no spaces).
* All averages use truncation toward zero (`abs(sum) // n`, sign re-applied).

## Commands

| Command | Success output |
|---|---|
| `CREATE <table> <c1,c2,...>` | `OK CREATED <table> <ncols>` |
| `INSERT <table> <id> <v1,...,vn>` | `OK INSERTED <table> <id>` |
| `UPDATE <table> <id> <col> <value>` | `OK UPDATED <table> <id>` |
| `DELETE <table> <id>` | `OK DELETED <table> <id>` |
| `FILTER <table> <col> <op> <value>` | `ROW <id> <v...>` lines then `END <count>` |
| `SORT <table> <col> <asc\|desc> <limit>` | `ROW <id> <v...>` lines then `END <n>` |
| `GROUP <table> <gcol> <vcol> <agg>` | `GROUP <key> <value>` lines then `END <n>` |
| `TOP <table> <col> <k>` | `TOP <id> <value>` lines then `END <n>` |
| `STATS <table> <col>` | `STATS <count> <sum> <min> <max> <mean>` |
| `TABLES` | `TABLE <name> <rows> <cols>` lines then `END <n>` |
| `UNDO` | `OK UNDO <kind> <table>` |
| `QUIT` | exits 0 |

* Max 64 tables, max 8 columns per table, row ids are non-negative integers.
* `op` is one of `eq ne lt le gt ge`; compared against the row value.
* `SORT`/`FILTER` list rows in ascending id order; `SORT` orders by value
  (`asc`/`desc`) with **ascending id as deterministic tie-break**.
* `TOP` orders by value **descending**, tie-break ascending id, then truncates
  to `k` rows. `SORT` limit 0 and `TOP` k=0 print `END 0`.
* `agg` is one of `sum avg min max count`; `GROUP` keys are listed in
  ascending numeric order. `avg` truncates toward zero.
* `STATS` on a table with zero rows prints `STATS 0 0 0 0 0`.
* All state-changing commands push a full snapshot before mutating; `UNDO`
  restores it (stack keeps the 100 most recent entries).
* `ERR <CODE>` on stdout, exit code stays 0. Codes: `SYNTAX`, `BAD_NAME`,
  `DUP_COL`, `TOO_MANY_COLS`, `TABLE_LIMIT`, `BAD_INT`, `BAD_OP`, `BAD_ARG`,
  `NO_TABLE`, `TABLE_EXISTS`, `NO_ROW`, `ROW_EXISTS`, `NO_COL`, `ARITY`,
  `NO_HISTORY`, `UNKNOWN_CMD`, `BAD_AGG`.

## Validation order
`CREATE`: arity → name → column list → exists → table limit.
`INSERT`: arity → table → id integer → value arity → value integers → row exists.
`UPDATE`: arity → table → id → row → column → value integer.
`DELETE`: arity → table → id → row.
`FILTER`: arity → table → column → op → value integer.
