# Business Tycoon — CLI Contract

All money values are integer cents. All divisions are floor divisions of non-negative
integers, so every language produces identical results. Blank lines are ignored,
`QUIT` and EOF exit with status 0, and every rejected command prints a single
`ERR <CODE>` line on stdout while the process keeps running.

## State
`cash`, `capacity` (max total stock units), `tick`, `marketing` (cents spent on ads),
`profit` (realized), `revenue` (accumulated), employees keyed by id, and SKUs keyed
by name with `qty`, `price` and `basis` (remaining cost basis in cents).

## Commands
* `INIT <cash> <capacity>` — reset the company; capacity limits summed stock.
* `HIRE <id> <name> <skill> <salary>` — new employee, skill 0..100.
* `FIRE <id>` / `RAISE <id> <pct>` — payroll transitions (`salary*(100+pct)//100`).
* `BUY <sku> <qty> <unit_cost>` — spend `qty*unit_cost`, add to cost basis.
* `PRICE <sku> <price>` — set the unit selling price.
* `SELL <sku> <qty>` — revenue `qty*price`; basis removed proportionally
  (`basis*qty//stock_before`) and realized profit accumulated.
* `MARKET <budget>` — spend cash on advertising; demand level `min(9, marketing//5000)`.
* `STEP <n>` — advance n ticks: pay payroll, decay marketing by 10% (`m*9//10`),
  then auto-sell `min(stock, 1+level)` units per priced SKU in ascending SKU order.
* `UNDO` — restore the snapshot taken before the most recent successful mutation.
* `STATE` / `STATS` — single-line summaries; `QUERY EMP|INV|SKU|EMPMIN|LOWSTOCK`.
* `TOP <k>` — employees ranked by `skill*skill*100//(salary+1)` descending, then
  skill descending, salary ascending, id ascending.

## Error codes
`SYNTAX` wrong arity, `ARG` non-integer/garbage word, `DOMAIN` out-of-range value,
`UNKNOWN` unknown command or subcommand, `STATE` command before INIT, `DUPLICATE`
employee id, `NOT_FOUND` unknown employee/SKU, `FUNDS` cash shortfall, `CAPACITY`
warehouse overflow, `STOCK` oversell, `LIMIT` entity-count ceiling, `UNDO_EMPTY`.
