# Retail Simulator (Model B)

A deterministic stdin/stdout management game. All money is integer cents, all
rates are integer basis points, and all demand calculations use non-negative
floor division. Blank lines are ignored. `EXIT`, `QUIT` and EOF terminate with
status 0. Every rejected command prints exactly one `ERR <CODE>` line and never
changes state.

## Commands

- `INIT capital=<0..1000000000000000> reputation=<0..10000>`
  Starts a clean store. Resets products, tick and undo history.
- `OPEN sku=<ID> price=<1..1000000> cost=<0..1000000> stock=<0..100000>`
  Adds a unique product and finances its opening inventory at `cost * stock`.
- `UPDATE sku=<ID> [price=<1..1000000>] [stock=<0..100000>]`
  Changes a price and/or sets absolute stock. Stock increases are bought at the
  product cost; decreases are returned at cost. At least one field is required.
- `STEP ticks=<1..1000>`
  Advances deterministic ticks. Demand uses reputation and price markup; sales
  are capped by stock. Revenue, gross margin and reputation are accumulated.
- `ROLLBACK [steps=<1..1000>]`
  Restores a prior state. `steps` defaults to 1 and cannot exceed undo depth.
- `FILTER [min_price=] [max_price=] [min_stock=] [max_stock=] [sort=sku|price|stock|sold|margin] [limit=<1..100>]`
  Filters and sorts products, returning at most `limit` rows (default 10).
- `REPORT [top=<0..10>]`
  Returns store totals, price/stock KPIs and the top gross-margin products.

## Model

Each open inventory purchase moves capital into inventory at cost. A sale adds
`price` cents to capital and records `price - cost` as gross margin; inventory
is reduced at cost. Equity is `capital + inventory_value`. Demand per product
per tick is:

```
attraction = 200 + reputation // 5
markup_pct = ((price - cost) * 100) // price
factor     = 120 - markup_pct // 2
demand     = (attraction * factor) // 10000
```

Sales satisfaction adds `min(200, sold * 2)` reputation per tick, and each
stockout subtracts 120. Reputation is clamped to `0..10000`. Products are
visited in ascending SKU order for deterministic output.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR STATE`, `ERR NOT_FOUND`, `ERR EXISTS`,
`ERR CAPITAL`, `ERR HISTORY`, `ERR RANGE`, `ERR LIMIT`.

The process exits 0 for errors; only an absent executable or build failure is a
runner failure.
