# Retail Manager (Model B)

A deterministic stdin/stdout retail-management simulation. All money is exact
integer units. Commands are case-insensitive; blank lines are ignored.

## State
A store has cash, shelf capacity, scheduled staff, day counter, products
(`sku`, quantity, unit cost, unit price), cumulative revenue/expense, units sold,
and per-SKU sales. `INIT` resets the store and journal baseline.

## Commands
- `INIT cash=<0..1000000000> capacity=<1..100000> staff=<0..100>`
- `STOCK sku=<1..16 alnum/_> qty=<1..10000> cost=<0..100000> price=<1..100000>`
  Adds stock (restock merges quantity and replaces cost/price), deducts cash.
- `TICK demand=<0..10000> staff=<0..100> marketing=<0..10000>`
  Advances one day. Demand is boosted by staff and marketing, distributed by
  price scores, sales are capped by stock, and payroll/overhead/marketing are paid.
- `FILTER min_price=<int> max_price=<int> sort=<price|stock|sold|sku> order=<asc|desc> limit=<1..50>`
  Optional arguments have defaults 0, 100000, sku, asc, 10. Output count is the
  pre-limit number of matches; ties use ascending SKU.
- `ROLLBACK steps=<1..1000>` Replays to a journal snapshot; a new mutation discards
  snapshots beyond the restored cursor.
- `REPORT` Prints day, cash, stock, revenue, all-time profit, margin basis points,
  units sold, median catalog price and best-selling SKU.
- `EXIT` / EOF Stop with exit code 0.

## Deterministic rules
Price score is `10000 // price`. Effective demand is
`demand + staff*10 + marketing//100`. Each product receives
`effective * score // total_score` potential units, capped by stock. Daily costs are
`staff*500 + marketing + 1000`. Profit uses sign-explicit truncating integer division
for margin basis points. Bad input prints `ERR <CODE>` and does not change state.
