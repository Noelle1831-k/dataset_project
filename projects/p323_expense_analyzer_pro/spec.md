# Expense Analyzer Pro — line protocol

All input is read from stdin, one command per line. Blank lines are ignored.
`QUIT` or end of input exits with code 0. Unknown commands print `ERR UNKNOWN <CMD>`.
Amounts are integer cents. Dates are `YYYYMMDD` integers between 20000101 and 21001231.

## Commands

- `ADD <id> <category> <amount> <date>` — create an expense; id unique.
- `UPDATE <id> <category> <amount> <date>` — replace category/amount/date.
- `DEL <id>` — remove an expense.
- `BUDGET <category> <limit>` — set a monthly budget limit for a category.
- `LIST [category] [lo] [hi]` — list expenses ordered by (date asc, id asc).
- `RANK <k>` — top-k categories by total spend (total desc, category asc).
- `REPORT` — per-category totals vs budget, global mean/median, top category and forecast.
- `UNDO` — revert the most recent state change (history depth 64).

## Success output

```
OK ADD <id>            OK UPDATE <id>        OK DEL <id>
OK BUDGET <cat> <limit> OK UNDO <KIND>
LIST <count>
E <id> <cat> <amount> <date>
RANK <n>
R <rank> <cat> <total>
REPORT <ncat> <total>
C <cat> <total> <budget> <variance> <status>
MEAN <count> <mean>
MEDIAN <median>
TOP <cat> <total>
FORECAST <projected>
```

`variance = budget - total`; status is `UNSET` when no budget was set, else
`OVER` if total > budget, `EXACT` if equal, otherwise `UNDER`.
Median uses the middle element for odd counts and the integer floor of the two
middle elements for even counts. Forecast is `total * 30 // distinct_dates`, 0 when empty.
`TOP - 0` is printed when no expense exists.

## Error output (always exit code 0)

`ERR ARG_COUNT`, `ERR ID`, `ERR CAT`, `ERR AMOUNT`, `ERR DATE`, `ERR DUP`,
`ERR NOT_FOUND`, `ERR RANGE`, `ERR K`, `ERR UNDO_EMPTY`, `ERR UNKNOWN <CMD>`.
