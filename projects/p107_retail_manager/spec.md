# Retail Manager (p107_retail_manager)

Deterministic stdin -> stdout management simulation. No clocks, no RNG, integer arithmetic only.

## Commands

| Command | Meaning |
| --- | --- |
| `INIT <cash> <capacity>` | Reset the store. cash in 0..100000000, capacity in 1..10000. |
| `STOCK <sku> <qty> <unit_cost>` | Buy qty units at unit_cost. Requires existing SKU or free shelf room, cash cover, qty 1..5000, cost 1..100000. Weighted average cost uses floor division. |
| `PRICE <sku> <price>` | Set selling price 1..100000 for an existing SKU. |
| `STAFF <emp> <wage>` | Hire/update employee when wage 1..5000 (max 6 staff); wage 0 fires the employee. |
| `STEP <days>` | Advance 1..30 days: pay wages, generate demand, sell stock, update reputation and ledger. |
| `UNDO` | Restore the snapshot taken before the last mutating command. |
| `REPORT <mode> [arg]` | `STATE`, `LIST`, `QUERY <sku>`, `RANK <k>`, `STATS`. |
| `QUIT` | Exit code 0. EOF also exits 0. Blank lines ignored. |

## Demand model (per SKU per day)

- base = `12 + reputation / 4`
- markup basis points `bp = (price - cost) * 10000 / cost` (cost > 0, non-negative divisor)
  - `bp <= 5000`: demand = `base * 3 / 2`
  - `bp <= 10000`: demand = `base`
  - `bp <= 20000`: demand = `base * 3 / 4`
  - else: demand = `base / 2`
- add `3 * staff_count`, capped at `+15`; with zero staff demand is halved.
- demand is at least 1. `sold = min(demand, qty)`.
- Full fill: reputation +1. Shortfall: reputation -2. Per day the changes are aggregated over all
  eligible SKUs, then clamped to 0..100, so container iteration order never matters.

Cash receives `sold * price`; cogs accrues `sold * cost`. Wages are paid before trading each day.
If cash is negative after a day the store is `BANKRUPT`; STEP then answers `ERR BANKRUPT`.

## Output formats

```
OK INIT day=0 cash=<c> capacity=<cap>
OK STOCK <sku> qty=<q> cost=<c> cash=<c>
OK PRICE <sku> price=<p>
OK STAFF <emp> wage=<w>
OK FIRE <emp> staff=<n>
OK STEP days=<n> day=<d> cash=<c> revenue=<r> profit=<p>
OK UNDO day=<d> cash=<c>
STATE day=<d> cash=<c> capacity=<cap> used=<u> rep=<r> staff=<n> status=<OK|BANKRUPT>
SKU <id> qty=<q> cost=<c> price=<p> sold=<s> revenue=<r> profit=<p>
LIST <n>
RANK <i> <id> profit=<p> revenue=<r> sold=<s>
STATS skus=<n> active=<a> sold=<s> revenue=<r> cogs=<c> wages=<w> gross=<g> net=<n> lost=<l> avg=<avg> median=<m>
```

Profit for a SKU is `revenue - cogs` (integer, may be negative). `avg` is the floor integer
mean profit over SKUs with at least one unit sold; `median` is the lower median of that set.

## Errors

All errors print `ERR <CODE>` on stdout and keep the process running with exit code 0:
`SYNTAX`, `ARG`, `STATE`, `NO_SKU`, `NO_EMP`, `CAPACITY`, `CASH`, `LIMIT`, `NO_UNDO`, `BANKRUPT`.

## Ranking

`RANK <k>` orders SKUs by profit desc, then revenue desc, then id ascending, and emits at
most k rows (k in 1..20). `LIST` orders by id ascending.
