# Financial Expense Analyzer (Model B)

## Protocol
A line-oriented engine reads `stdin`, writes one result per non-blank input line, and exits with code 0 on `EXIT`, `QUIT`, or EOF. Tokens are separated by ASCII whitespace. Commands are case-sensitive. Malformed input prints `ERR <CODE>` and never changes state.

## Commands
- `BUDGET <category> <limit_cents>` sets or replaces a category limit. Limit range: 0..1000000000.
- `REGISTER <id> <category> <amount_cents> <day>` adds a unique expense. Id: `[A-Za-z0-9_-]{1,16}`. Category: lowercase `[a-z][a-z0-9_-]{0,15}`. Amount: 0..1000000000. Day: 1..366.
- `UPDATE <id> <amount_cents> <day>` changes amount and day; the category is immutable.
- `REMOVE <id>` deletes a registered expense.
- `ROLLBACK <steps>` undoes the last `steps` successful mutations, including budget changes. Steps: 0..history length.
- `REPORT SUMMARY` prints every category (budget-only or expense-bearing) in category order, totals, overspend alerts/tips, and a top-three category rank.
- `REPORT CATEGORY <category>` prints that category's exact metrics and its expenses sorted amount-descending then id-ascending.
- `REPORT TOP <k>` prints up to `k` expenses globally, sorted amount-descending then id-ascending. `k` range: 1..1000000.
- `EXIT` prints `BYE`; `QUIT` is an accepted alias of `EXIT`.

## Exact output
Successful mutation lines: `OK BUDGET <category> <limit>`, `OK REGISTER <id>`, `OK UPDATE <id>`, `OK REMOVE <id>`, `OK ROLLBACK <applied> <history_left>`.

Summary category line: `CATEGORY <cat> spent=<n> budget=<n|none> used_bps=<n> status=<OVER|WATCH|OK|UNBUDGETED>`.
`used_bps = floor(spent*10000/limit)` for a positive limit; a zero budget yields 0 when spent is 0, otherwise 10000. Status is UNBUDGETED without a budget, OVER when spent > limit, WATCH when `spent*10000 >= limit*9000`, otherwise OK. The total line is `TOTAL spent=<n> budget=<n> remaining=<n> entries=<n> categories=<n>`. A negative remaining is allowed. For each OVER category print `ALERT <cat> over=<n>` then `TIP <cat> trim=<n>`. Rank lines are `RANK <1..3> <cat> <spent>` using spent-descending, category-ascending order.

Category detail begins with `CATEGORY <cat> spent=<n> count=<n> mean=<n> median=<n> p90=<n> max=<n>`, where mean is floor(sum/count), median is the floor average of central values, and p90 uses the nearest-rank ceiling of 0.9*count. Then `EXPENSE <id> <amount> <day> <category>` lines.

Top report is `TOP <rank> <id> <amount> <category> <day>` followed by `TOPN total=<sum> count=<n>`. An empty top report has only `TOPN total=0 count=0`.

## Error codes
`ERR SYNTAX`, `ERR UNKNOWN_COMMAND`, `ERR TOO_MANY`, `ERR BAD_ID`, `ERR BAD_CATEGORY`, `ERR BAD_AMOUNT`, `ERR BAD_DAY`, `ERR BAD_LIMIT`, `ERR BAD_STEPS`, `ERR BAD_K`, `ERR BAD_MODE`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR NO_HISTORY`, `ERR EMPTY`.

All arithmetic is non-negative integer arithmetic. Rollback replays inverse snapshots in last-in-first-out order. Reports and rankings always use explicit multi-key tie-breaks.
