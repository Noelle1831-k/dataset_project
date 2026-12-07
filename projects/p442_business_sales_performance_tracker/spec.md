# Business Sales Performance Tracker

Line protocol engine. Blank lines are ignored; `QUIT` or EOF exits with code 0.
All money values are integer cents; all ratios are integer basis points.

## Commands

- `ADD <sale_id> <rep_id> <region> <amount> <units> <month>`
  Creates an active sale. Identifiers are 1-24 chars of `[A-Za-z0-9_-]`.
  amount `0..100000000`, units `0..100000`, month `1..12`. Duplicate id ->
  `ERR DUP`; ledger at capacity (1000) -> `ERR FULL`.
  Reply: `OK ADD <sale_id>`.
- `UPDATE <sale_id> <amount> <units>` replaces the two numeric fields.
  Reply: `OK UPDATE <sale_id>`; unknown id -> `ERR NOTFOUND`.
- `DEL <sale_id>` deletes an active sale. Reply: `OK DEL <sale_id>`.
- `GOAL <rep_id> <target>` sets or replaces a rep target (`0..100000000`).
  Reply: `OK GOAL <rep_id>`.
- `QUERY <rep|ALL> <month|0> <region|ALL>` lists matching active sales,
  sorted by amount descending then sale id ascending.
  Rows: `SALE <id> <rep> <region> <amount> <units> <month>`; none -> `NONE`.
- `RANK <month|0> <k>` aggregates active sales per rep for the month filter.
  Ratio is `achieved*10000/target` floor when a positive target exists, else 0.
  Sort achieved desc, units desc, rep id asc; emit the first k (1..100).
  Rows: `RANK <pos> <rep> <achieved> <units> <bp>`; none -> `NONE`.
- `STATS <month|0>` emits one line:
  `STATS count=<n> total=<c> units=<u> mean=<c> median=<c> max=<c> min=<c> regions=<n> top=<region|-> outliers=<n>`
  `mean` is floor(total/count). Median of even count is floor((a+b)/2).
  An outlier is a sale with amount strictly greater than twice the mean
  (when mean > 0). `top` is the region with the largest total, ties by name.
- `HISTORY <n>` lists up to n (1..50) undoable actions, newest first:
  `H <seq> <KIND> <key>`. Empty -> `NONE`.
- `UNDO` reverts the newest undoable action and replies `UNDO <KIND> <key>`;
  nothing to undo -> `ERR EMPTY`.

## Errors

`ERR SYNTAX` (wrong arity), `ERR ARG` (malformed scalar/identifier),
`ERR RANGE` (numeric domain), `ERR NOTFOUND`, `ERR DUP`, `ERR FULL`,
`ERR EMPTY`, `ERR UNKNOWN`. Every error is printed on stdout and the process
continues; the exit code is always 0 except for usage-free normal termination.
