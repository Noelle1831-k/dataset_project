# ExpensePlanner CLI Specification

ExpensePlanner is a deterministic line-protocol expense ledger. Input is read from
standard input, one command per line. Blank lines are ignored. `QUIT` or end of file
terminates with exit code 0. Every malformed or impossible request prints an error
line and the session continues.

All money is stored as integer cents. Categories are normalized to lowercase and
must match `[a-z0-9][a-z0-9_-]{0,19}`; the word `all` is reserved for queries.
IDs are positive integers, amounts and budget limits are non-negative integers,
days are non-negative integers, and TOP counts are positive.

## Commands

- `ADD <id> <category> <amount> <day>` creates an expense. Duplicate IDs are rejected.
- `UPDATE <id> <category> <amount> <day>` replaces an existing expense.
- `DELETE <id>` removes an expense.
- `BUDGET <category> <limit>` sets a category spending limit (zero is valid).
- `QUERY <category|ALL> <from_day> <to_day>` lists matching expenses in day-ascending,
  amount-descending, id-ascending order.
- `TOP <k> <from_day> <to_day>` returns the k largest expenses in the range, ordered
  by amount descending, then day ascending, then id ascending.
- `REPORT <from_day> <to_day>` prints aggregate statistics and per-category totals.
- `UNDO` reverts the most recent successful ADD, UPDATE, DELETE, or BUDGET.

## Output

Successful writes print `OK <operation> <target>`. Query prints `OK <count>` followed
by `EXP <id> <category> <amount> <day>` lines. TOP prints `TOP <count>` followed by
the same expense lines. REPORT prints:

`REPORT <count> <total> <mean> <median> <max> <over_budget> <category_count>`

followed by `CAT <category> <total> <count> <limit> <OVER|OK>` lines sorted by total
descending then category ascending. An unset budget is shown as limit `-1` and is OK.

Error codes are `ERR ARG`, `ERR RANGE`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR HISTORY_EMPTY`, and `ERR CMD`.
