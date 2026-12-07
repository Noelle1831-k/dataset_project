# Financial Scheduler

Line protocol. Blank lines ignored; `QUIT` or EOF exits 0. Amounts are integer cents.
Kinds are `INCOME` or `EXPENSE`; days are 1..31; IDs/categories are alphanumeric tokens
starting with a letter (max 24 chars). All invalid requests print `ERR <CODE>` and continue.

## Commands
- `ADD id kind amount day category`
- `UPDATE id amount day category` (kind unchanged)
- `DELETE id`
- `LIST from to [kind]` -> one `ITEM id kind amount day category` per match, then `LISTEND count`
- `RANK from to k [kind]` -> top-k by amount descending, then day ascending, then id ascending.
  Each `RANK index id amount day category`; final `RANKEND shown total`.
- `SUMMARY from to` -> `SUMMARY income=N expense=N net=N count=N avg_expense=N median_expense=N top_category=X`
  `avg_expense` floors expense total over expense count. Median floors the middle pair.
  `top_category` is the expense category with the largest total, ties lexicographically smallest,
  or `NONE` when no expenses.
- `UNDO` -> inverse of the most recent successful mutation; `UNDO EMPTY` when none.

Sorting: day ascending then id ascending for LIST; ranking uses amount descending then day then id.
Errors: `ERR ARGS`, `ERR TYPE`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`, `ERR CAPACITY`, `ERR UNKNOWN`.
