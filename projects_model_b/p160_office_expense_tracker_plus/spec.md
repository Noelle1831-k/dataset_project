# Office Expense Tracker Plus (Model B)

Integer-only stdin/stdout protocol. Every malformed line prints `ERR <CODE>` and leaves state unchanged.

## Commands
- `REGISTER <id> <category> <amount_cents>`
- `UPDATE <id> <amount_cents> [category]`
- `REMOVE <id>`
- `BUDGET <category> <limit_cents>`
- `REPORT FILTER <category|*> <min_cents> <max_cents>`
- `REPORT STATS <category|*>`
- `REPORT TOP <count>`
- `REPORT CATEGORIES`
- `ROLLBACK <steps>`
- `EXIT` / `QUIT` / EOF

Identifiers and categories use 1..24 ASCII alphanumeric, `_` or `-` characters. Amounts,
budgets and steps are integers in 0..1000000000 (steps/top additionally capped at 1000).
Filtering is inclusive. Reports use integer floor mean, lower median (`sorted[n/2]`)
and nearest-rank p90 (`sorted[(90*n+99)/100 - 1]`). Ties sort by identifier or category.
`over_budget` means spend strictly exceeds a defined category budget. Errors: `SYNTAX`,
`ARG`, `DUPLICATE`, `NOT_FOUND`, `RANGE`. Exit code is always 0.
