# Inventory Manager CLI Specification

Pure stdin -> stdout line protocol. One command per line, tokens separated by
whitespace. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every rejected command prints exactly one `ERR <CODE>` line and keeps running.

All money and quantity values are integers (cents and units). No floating point
is used anywhere, so all four language ports agree bit for bit.

## State

- `cash` (>= 0), `capacity` (>= 0), `tick` (mutation counter), `holding`
  (accumulated holding cost), `cogs` (cost of fulfilled goods), and one record
  per SKU: `on_hand`, `avg_cost`, `sold`, `revenue`, `stockouts`, `demand`.
- Holding cost accrues after each successful BUY/SELL at 1 cent per unit still
  on hand across the whole warehouse.
- The undo stack keeps the 64 most recent pre-mutation snapshots.

## Commands

### INIT <cash> <capacity>
Reset all state. `cash >= 0`, `0 <= capacity <= 1e9`. Clears history.
Output: `OK INIT <cash> <capacity>`

### BUY <sku> <qty> <unit_cost>
Purchase stock. `1 <= qty`, `0 <= unit_cost`. Errors, in order: argument syntax,
range, SKU shape, uninitialized state, `ERR CASH` when `qty*unit_cost > cash`,
`ERR CAPACITY` when `qty` would exceed warehouse capacity.
Weighted average cost uses floor division:
`avg = (on_hand*avg_cost + qty*unit_cost) // (on_hand + qty)`.
Push undo snapshot; `tick += 1`; accrue holding cost.
Output: `OK BUY <sku> <on_hand> <cash>`

### SELL <sku> <qty> <unit_price>
Sell up to available stock. `1 <= qty`, `0 <= unit_price`. Unknown SKU is
created with zero stock, so the whole order becomes a stockout. Fulfilled units
add `fulfilled*unit_price` cash and `fulfilled*avg_cost` COGS. Any shortfall is
added to `stockouts`; `demand` grows by the requested quantity.
Push undo snapshot; `tick += 1`; accrue holding cost.
Output: `OK SELL <sku> <fulfilled> <missed> <cash>`

### QUERY <sku>
Print the record, or `ERR NOENT` when the SKU was never traded.
Output: `SKU <sku> onhand=<n> avg_cost=<n> sold=<n> revenue=<n> stockouts=<n> demand=<n>`

### RANK <k>
Top `k` SKUs ordered by revenue descending, then SKU name ascending.
`k >= 1`; the list is clamped to the number of known SKUs.
Output: `RANK <count>` then `<pos> <sku> <revenue> <sold>` per line.

### STATS
Aggregate report. `stockout_bps = stockouts*10000 // max(1,demand)`,
`turnover_bps = sold*10000 // max(1,onhand)`, `median_cost` is the floor middle
of `avg_cost` over SKUs with positive `on_hand`,
`score = revenue*10000//max(1,cogs) - holding*10000//max(1,cogs)`.
Output: `STATS skus= onhand= cash= revenue= cogs= holding= sold= stockout_bps= turnover_bps= median_cost= score=`

### UNDO
Restore the newest snapshot (cash, tick, holding, COGS and all SKU records) and
set `tick` to the snapshot tick plus one. `ERR UNDO` when no snapshot exists.

## Error codes
`ERR ARGS` bad token count or non-integer literal, `ERR RANGE` out-of-range or
negative value, `ERR SKU` malformed SKU (1..12 chars of `A-Z a-z 0-9 _`),
`ERR STATE` command before INIT, `ERR CASH`, `ERR CAPACITY`, `ERR NOENT`,
`ERR UNDO`, `ERR CMD` unknown verb.
