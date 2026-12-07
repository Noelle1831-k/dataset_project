# Inventory Manager (Model-B)

A deterministic stdin/stdout management simulation. All money values are integer
cents and all ratios are integer basis points (0..10000). Blank lines are ignored;
`EXIT`, `QUIT` or EOF stop the engine with exit code 0. Invalid requests print
exactly one `ERR <CODE>` line and leave state unchanged unless noted.

## Commands

- `INIT capacity=<int> budget=<int>` — reset the company. Capacity is maximum total
  units across all products; budget is starting cash in cents.
- `ADD sku=<id> price=<int> cost=<int> reorder=<int>` — register a unique product
  with zero stock. `sku` is 1..32 chars of letters, digits, `_` or `-`.
- `RECEIVE sku=<id> qty=<int> [unit_cost=<int>]` — purchase stock. Cash drops by
  `qty * cost`; stock may not exceed capacity. Unit cost becomes the weighted floor
  average. Default cost is the product's current unit cost.
- `SELL sku=<id> qty=<int> [price=<int>]` — satisfy as much demand as possible.
  Missing units count as stockouts. Revenue and cash use the filled quantity.
- `FILTER [min_stock=<int>] [max_stock=<int>] [sort=stock|value|sku] [top=<int>]`
  — inclusive stock-range scan. Defaults are `min_stock=0`, `max_stock=10^12`,
  `sort=sku`, `top=1000`. Sorted values are descending for stock/value and
  ascending for sku, with sku as the final tie-breaker.
- `ROLLBACK steps=<int>` — restore the previous state for the last N successful
  ADD/RECEIVE/SELL operations. N must be between 1 and the journal length.
- `REPORT [sku=<id>] [top=<int>]` — aggregate warehouse metrics, one product
  inspection, or a service leaderboard. `sku` and `top` are mutually exclusive.

## Status rules

`OUT` when stock is 0, `LOW` when stock is positive and `<= reorder`, otherwise
`OK`. Product value is `stock * unit_cost`. A service score is
`sold_units * 10000 // received_units` (0 when none received). Median stock uses
the lower median; p90 uses index `(n-1)*90//100` after an ascending sort.

## Output

Successful mutations begin with `OK <COMMAND> ...`. FILTER emits one `ITEM` line
per match after its `OK FILTER count=<n>` header. REPORT emits one aggregate line,
followed by RANK lines (top) or one SKU line (inspection).
