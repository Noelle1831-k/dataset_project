# BudgetOptimizerPlus (Model B)

Integer-first stdin/stdout budget optimizer. Monetary values are integer cents;
rates are basis points (0..10000). Blank lines are ignored. `EXIT` and `QUIT`
always stop with status 0.

## Commands
- `REGISTER id= NAME= income= savings=` creates an ACTIVE profile. Income > 0,
  savings rate 0..10000. Duplicate ids are rejected.
- `BUDGET id= category= limit=` creates or updates a category envelope. Every
  successful mutation is snapshotted for rollback.
- `SPEND id= category= amount=` records spending against an existing envelope.
  State is OK, WARN at >= 9000 utilization basis points, or OVER past the limit.
- `ROLLBACK id= steps=` restores the state before the last N mutations of that
  profile and consumes those journal entries.
- `FILTER category= [min=] [max=] [sort=spent|budget|id|name] [order=asc|desc]`
  emits matching profiles; numeric order sorts id ascending on ties.
- `REPORT id=` emits exact totals, utilization, mean, floor median, nearest-rank
  p95 of category spends, over-budget count and a deterministic status.
- `TOP n= [category=]` ranks overall spending or one category, descending,
  with id ascending ties.

## Errors
Syntax, type, range, unknown key, duplicate, missing profile, missing budget,
empty journal, bad rollback distance and unknown commands yield one
`ERR CODE` line. Invalid input never crashes and never changes state.
