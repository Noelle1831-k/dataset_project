# Retail Simulator CLI Specification

The engine reads whitespace-separated commands from standard input and writes
one or more deterministic lines to standard output. Blank lines are ignored.
`QUIT` or end-of-file exits with status 0. Invalid input prints `ERR <CODE>`
and processing continues. All money values are integer cents.

## Commands

### `INIT <cash> <capacity> <daily_fee>`
Reset the store. `cash` is in `[0, 1000000000000]`, `capacity` in `[1, 50]`,
and `daily_fee` in `[0, 1000000000]`. Output:
`OK INIT cash=<cash> capacity=<capacity> fee=<fee>`

### `ADD <id> <name> <category> <cost> <price> <stock>`
Create a unique product. Words are 1-32 characters from `[A-Za-z0-9_-]`.
`cost` and `price` are in `[1, 1000000000]`; `stock` is in `[0, 10000]`.
The initial stock is purchased immediately, so `cash -= cost * stock`.
Output: `OK ADD id=<id> stock=<stock> cash=<cash>`

### `UPDATE <id> <price> <stock> <promo_bp>`
Set the list price, absolute stock level, and promotion basis points.
`promo_bp` is in `[0, 9000]`. Increasing stock purchases the difference at
`cost`; decreasing stock does not refund cash. Output:
`OK UPDATE id=<id> price=<price> stock=<stock> promo=<promo_bp> cash=<cash>`

### `DELETE <id>`
Remove an existing product. Its accumulated sales remain in the snapshot
history and can be restored with `UNDO`. Output:
`OK DELETE id=<id> products=<count> cash=<cash>`

### `ADVANCE <days>`
Simulate `days` in `[1, 365]` business days. For each day `d` starting at 1
and each product at zero-based list position `i`:
`eff = max(1, (price * (10000 - promo_bp)) // 10000)`;
`demand = 2 + (cost * 10) // eff + promo_bp // 1000 + ((d + i) % 3)`;
`sold = min(stock, demand)`. Cash increases by `eff * sold`; stock and sold
are updated, and cumulative revenue increases by `eff * sold`. After every
day the daily fee is paid. Output:
`OK ADVANCE days=<days> sold=<sold_this_call> revenue=<revenue_this_call> fees=<fees_this_call> cash=<cash>`

### `UNDO [n]`
Restore the state before the last `n` successful mutations (default 1).
History holds at most 1000 snapshots. Output:
`OK UNDO reverted=<n> cash=<cash> products=<count>`

### `QUERY ...`
- `QUERY ALL` lists all products.
- `QUERY FILTER <category|*> <max_price|-1>` filters by exact category and
  list price ceiling.
- `QUERY TOP <k> [category|*]` ranks by profit descending, units sold
  descending, then id ascending.
- `QUERY FIND <term>` searches case-sensitive substrings in id and name.
- `QUERY STATS` emits the aggregate row described below.

Listing rows are sorted by id and formatted as:
`P id=<id> name=<name> category=<category> stock=<n> price=<p> eff=<e> promo=<bp> sold=<n> revenue=<r> profit=<m>`
Rank rows are formatted as:
`R rank=<n> id=<id> profit=<m> sold=<n>`
Every query ends with `DONE count=<n>`.

### `QUERY STATS`
Emit one aggregate row:
`STATS products=<n> stock=<n> sold=<n> revenue=<r> profit=<m> cash=<c> fees=<f> mean_price=<a> median_price=<d> top=<id|->`
Means and medians are floor integer values; for an even count the median is
the floor of the two middle prices. `top` uses the ranking order.

## Error codes
`ERR NO_INIT`, `ERR ARG_COUNT`, `ERR INT`, `ERR RANGE`, `ERR WORD`,
`ERR UNKNOWN`, `ERR DUPLICATE`, `ERR CAPACITY`, `ERR FUNDS`,
`ERR NOT_FOUND`, `ERR HISTORY`, `ERR MODE`.
