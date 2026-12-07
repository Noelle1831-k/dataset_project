# Retail Empire — CLI Specification

A deterministic, tick-based retail management engine. All money is integer
cents, awareness is integer percentage points, and every arithmetic step is
integer-only (floor division on non-negative values).

## Commands

| Command | Arguments | Meaning |
| --- | --- | --- |
| `INIT` | `cash capacity` | Open the storefront. `cash` in cents, `capacity` in shelf units. |
| `ADD` | `sku name price cost stock category` | Add a product line; buys `stock` units at `cost` each. |
| `PRICE` | `sku price` | Re-prices a product line. |
| `BUY` | `sku qty` | Restock `qty` units at the product cost. |
| `MARKET` | `budget` | Spend `budget` cents; awareness grows by `budget // 100`. |
| `STEP` | — | Advance one turn: sell units, collect revenue, pay overhead. |
| `UNDO` | — | Restore the state captured before the last mutation. |
| `RANK` | `k` | Top `k` products by revenue (`k = 0` means all). |
| `STATS` | — | Aggregate report lines `STATS <key> <value>`. |
| `QUIT` | — | Print `BYE` and exit `0`. |

EOF also exits `0`. Blank lines are ignored. Every malformed or invalid
request prints exactly one `ERR <CODE>` line and the engine keeps running.
Unknown verbs print `ERR UNKNOWN`, bad arity prints `ERR ARGS`, non-integers
print `ERR INT`, out-of-range integers print `ERR RANGE`.

## Domain codes

`ERR NO_INIT`, `ERR DUP_SKU`, `ERR NO_SKU`, `ERR CAPACITY`, `ERR NO_CASH`,
`ERR NO_HISTORY`.

## Demand model (per product, per STEP)

```
fair    = max(1, cost * 2)
factor  = category factor (grocery 12, apparel 10, other 10, electronics 8)
if price <= fair:  base = 8 + ((fair - price) * 20) // fair
else:              base = 8 - ((price - fair) * 8) // fair   (floor at 0)
demand  = (base * factor // 10) * (100 + awareness) // 100
units   = min(demand, stock)
```

Then `revenue = units * price`, `stock -= units`, `sold += units`,
`revenue_total += revenue`, `cash += revenue`. After the sales pass the engine
pays `overhead = 100 + capacity // 10 + turn * 5` cents and decays awareness to
`awareness * 4 // 5`. Marketing budget is capped at `cash`.

## STATS keys

`turns cash awareness products stock sold revenue cogs gross_profit overhead
marketing net inventory_value avg_price best_sku`.

`avg_price` is the integer mean of prices over product lines (0 when empty).
`best_sku` is the highest-revenue sku, ties resolved by the smaller sku, and
`-1` when no product exists.
