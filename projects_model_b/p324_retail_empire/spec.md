# Retail Empire (Model B)

Deterministic stdin/stdout retail-management simulator. All money is integer cents.
Blank lines are ignored. EXIT or QUIT terminates with status 0. Every rejected
command prints exactly one `ERR <CODE>` line and leaves state unchanged.

## Entities
A store has an id, region, cash, initial cash, cumulative revenue, units sold,
days open, campaign lift (basis points), remaining campaign days, and up to 32
SKUs. Each SKU tracks quantity, weighted-average unit cost, and a selling price
(price 0 means unpriced and therefore not sold).

## Commands
- `OPEN <store> <region> <initial_cash>` creates a store.
- `BUY <store> <sku> <qty> <unit_cost>` purchases inventory at weighted cost.
- `PRICE <store> <sku> <price>` sets a selling price for a known SKU.
- `CAMPAIGN <store> <budget> <lift_bps> <days>` buys a temporary demand lift.
- `STEP <days>` advances the simulation. For every store and SKU, demand is
  `clamp(3 + price_adjust + lift_bps//250, 1, 20)`, where the reference price is
  `cost*5//2` and each band is `max(1, reference//4)`. Units sold are the
  minimum of demand and stock. Sales add revenue to cash.
- `UNDO [count]` removes successful mutations from the journal and rebuilds.
- `REPORT ALL|STORE|REGION|RANK|STATS ...` renders deterministic reports.

## Reports
`REPORT ALL` lists stores sorted by id, then a TOTAL line. `STORE <id>` shows
summary plus ITEM lines sorted by SKU. `REGION <region>` filters stores.
`RANK [k]` is ordered by net profit desc, revenue desc, id asc. `STATS` reports
integer mean, median, 90th percentile, top net and a simple outlier count.
Net profit is `cash + inventory_book_value - initial_cash`.

## Error codes
SYNTAX, ARG, ID, REGION, SKU, EXISTS, NOT_FOUND, FUNDS, CAPACITY, EMPTY,
RANGE, PRICE, STATE. Invalid input never changes state and never aborts the loop.
