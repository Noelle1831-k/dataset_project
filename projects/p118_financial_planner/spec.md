# Financial Planner CLI

Line protocol. Blank lines are ignored. `QUIT` or EOF exits 0. All money is integer cents.

Commands:
- `ADD <id> <IN|EX> <category> <amount> <day>`: add transaction. id 1..1000000000, amount 0..1000000000000, day 1..31. Category is 1..15 alphanumeric/underscore characters.
- `UPDATE <id> <amount> <day>`: replace amount/day, preserving kind/category.
- `DEL <id>`: delete transaction.
- `BUDGET <category> <limit>`: create or replace a monthly category limit (0..1000000000000).
- `UNDO`: restore the state before the most recent successful ADD/UPDATE/DEL/BUDGET.
- `QUERY <IN|EX|ALL> <category|ALL> <min_amount> <max_amount> <min_day> <max_day>`: filtered ledger, ordered by day ascending, amount descending, id ascending. Prints `RESULT <count>`, transaction rows, then `TOTAL <signed sum>`.
- `REPORT`: aggregate report, top 3 expense categories (spend desc, category asc), explicit-budget rows, and budget alert status.

Outputs: `OK ADD <id>`, `OK UPDATE <id>`, `OK DEL <id>`, `OK BUDGET <cat> <limit>`, `OK UNDO <remaining>`.
Errors are printed to stdout as `ERR <CODE>` and exit remains 0: `SYNTAX`, `CMD`, `ARG`, `ID_EXISTS`, `ID_NOT_FOUND`, `NO_UNDO`, `CAPACITY`.
`REPORT` format:
`REPORT TXNS=<n> INCOME=<in> EXPENSE=<out> NET=<net> AVG_EXP=<floor mean>`
`BUDGETS <count> <limit-sum> <over-count>`
`TOP <rank> <category> <spent> <limit> <basis-points| -1> <OK|WATCH|OVER|NONE>` (up to 3)
`BUDGET <category> <limit> <spent> <basis-points| -1> <status>` for every explicit budget, category ascending.
WATCH means spent is at least 90 percent of a positive limit; OVER means strictly greater than limit. NONE denotes no positive limit.
