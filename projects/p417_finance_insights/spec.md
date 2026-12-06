# Finance Insights CLI

Input is a line protocol; blank lines are ignored, `QUIT` or EOF exits 0.
Transactions have integer id `1..999999`, type `I` or `E`, amount `1..1000000000`
(cents), category `[a-z][a-z0-9_]{0,15}`, and a real calendar date `YYYYMMDD`
from 2000-01-01 through 2099-12-31.

Commands:
- `ADD id type amount category date` -> `OK ADD id`
- `UPDATE id type amount category date` -> `OK UPDATE id`
- `DEL id` -> `OK DEL id`
- `UNDO` -> `OK UNDO <ADD|UPDATE|DEL> <id>` (reverts the latest successful mutation)
- `LIST type|ALL category|ALL from to` -> `LIST n` then
  `id type amount category date`, ordered by date then id, inclusive date range
- `STATS` -> one integer-only summary line: totals, net, transaction count,
  floor mean expense, and integer median expense
- `TOP k` -> `TOP n` then category rows ordered by net descending, category
  ascending; row is `category net income expense count`

Errors are printed as `ERR <CODE>` and never stop the engine:
`UNKNOWN_CMD`, `ARGS`, `BAD_ID`, `BAD_TYPE`, `BAD_AMOUNT`, `BAD_CATEGORY`,
`BAD_DATE`, `BAD_FILTER`, `BAD_RANGE`, `DUP_ID`, `NOT_FOUND`, `BAD_K`,
`EMPTY_HISTORY`.
