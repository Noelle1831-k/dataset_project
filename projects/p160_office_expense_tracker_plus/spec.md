# Office Expense Tracker Plus — CLI Specification

All input is line oriented. Blank lines are ignored. Tokens are separated by
whitespace. A token is 1..16 characters from `[A-Za-z0-9_-]`. Integers are
parsed exactly (optional leading `-`, digits only). Money is stored in whole
cents. `QUIT` or end of input exits with status 0 without printing anything.

Every mutation pushes one undo record. At most 1000 live expenses and 64
category budgets are allowed.

## Commands

- `ADD <id> <cat> <amount> <day>` — create an expense. `amount` is 0..100000000,
  `day` is 1..366. Duplicate id gives `ERR DUP`; capacity gives `ERR FULL`.
  Success prints `OK <count>` where count is the live expense count.
- `UPD <id> <amount> <cat>` — replace amount and category. Missing id gives
  `ERR MISSING`. Success prints `OK <count>`.
- `DEL <id>` — remove an expense. Success prints `OK <count>`.
- `BUDGET <cat> <limit>` — set a category limit (0..100000000). Prints
  `OK BUDGET <cat> <limit>`.
- `TOP <k>` — rank by amount descending, then id ascending; `k` is 1..100.
  Prints `TOPLIST <m>` followed by `TOP <i> <id> <amount> <cat> <day>` rows.
- `RANGE <lo> <hi>` — expenses with `lo <= day <= hi` (0..366, lo<=hi), sorted
  by day then id. Prints `RANGE <m>` followed by
  `ROW <id> <cat> <amount> <day>` rows.
- `REPORT <cat>` — prints
  `REPORT <cat> count=<c> total=<t> mean=<m> max=<x> min=<n> over=<0|1>`;
  mean is integer floor division, `over=1` iff a budget exists and total exceeds it.
- `STATS` — prints
  `STATS count=<c> total=<t> mean=<m> median=<d> cats=<k> topcat=<cat|-> topcat_total=<t>`;
  median is the lower median of sorted amounts; topcat is the greatest category
  total, ties broken by lexicographically smaller category name.
- `UNDO` — reverse the latest mutation (ADD/UPD/DEL/BUDGET) and print
  `OK UNDO <KIND>`; empty history prints `ERR EMPTY_HISTORY`.
- `QUIT` — exit 0.

## Errors

`ERR ARG` (wrong token count), `ERR SYNTAX` (malformed token/integer),
`ERR RANGE` (numeric domain), `ERR DUP`, `ERR MISSING`, `ERR FULL`,
`ERR UNKNOWN` (unknown command). Errors print one line and exit code stays 0;
the session continues with the next line.
