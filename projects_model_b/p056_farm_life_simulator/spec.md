# Farm Life Simulator — Model-B Protocol

Deterministic tick-based farm simulation. Pure `stdin` -> `stdout`.
Blank lines are ignored. `EXIT` and `QUIT` stop the loop with exit code 0.
Every rejected line prints `ERR <CODE>` on one line and keeps the session alive.
All arithmetic is non-negative integer floor division (`a // b` on values `>= 0`).

## State

`tick`, `cash`, `plot_count`, `pen_count`, and:
- one plot slot per id `1..plot_count`: `crop` (or empty), `progress`
- one pen slot per id `1..pen_count`: `animal` (or empty), `feed`, `produced`, `starved`
- `inventory`: item name -> non-negative quantity

## Constant tables

Crops `name seed_cost grow_need base_price harvest_yield`:

```
barley  40  2   80  6
wheat   60  3  120  5
corn   110  5  220  8
pumpkin 180 7  400  4
```

Animals `name buy_cost feed_per_tick base_price yield product`:

```
chicken 120 1 90  3 egg
goat    240 1 160 4 goatmilk
cow     360 2 250 5 milk
```

Item base price = crop base price, or animal `base_price` for its product.
`FEED_UNIT_COST = 5`. Bounds: `MAX_PLOTS = 6`, `MAX_PENS = 6`.

## Season / weather (derived, never stored)

```
season_index = (tick // 12) % 4
season_name  = spring, summer, autumn, winter
season_bps   = 100, 92, 118, 130
weather_raw  = ((tick * 7) + 5) % 10
0..3 -> sunny (bps 105, growth 2)
4..6 -> cloudy (bps 100, growth 1)
7..8 -> rain  (bps 88, growth 1)
9    -> storm (bps 75, growth 0)
```

`unit_price(item) = ((base * season_bps) // 100 * weather_bps) // 100`, minimum `1`.

## Commands

### INIT `[cash=<n>] [plots=<n>] [pens=<n>]`
Defaults `cash=1000`, `plots=4`, `pens=2`. Ranges: cash `0..100000`, plots `1..6`, pens `1..6`.
Resets all state, clears the journal, pushes snapshot depth 1.
`OK INIT cash=<c> plots=<n> pens=<m> tick=0 season=spring weather=cloudy`

### PLANT `plot=<id> crop=<name>`
Validation order: missing arg -> `ERR MISSING_ARG`; non-numeric -> `ERR BAD_TYPE`;
plot outside `1..6` -> `ERR RANGE`; `plot > plot_count` -> `ERR NO_PLOT`;
unknown crop -> `ERR UNKNOWN_CROP`; plot occupied -> `ERR PLOT_BUSY`;
`cash < seed_cost` -> `ERR NO_CASH`.
`OK PLANT plot=<id> crop=<name> cost=<c> progress=0 tick=<t> cash=<c>`

### RAISE `pen=<id> animal=<name>`
Same validation order, `ERR NO_PEN`, `ERR UNKNOWN_ANIMAL`, `ERR PEN_BUSY`, `ERR NO_CASH`.
`OK RAISE pen=<id> animal=<name> cost=<c> tick=<t> cash=<c>`

### TEND `pen=<id> amount=<n>`
Order: missing -> `MISSING_ARG`; non-numeric -> `BAD_TYPE`; pen outside `1..6` -> `RANGE`;
`pen > pen_count` -> `NO_PEN`; pen empty -> `PEN_EMPTY`; amount outside `1..50` -> `RANGE`;
`cash < amount*5` -> `NO_CASH`.
`OK TEND pen=<id> amount=<n> cost=<c> feed=<total> cash=<c>`

### ADVANCE `[ticks=<n>]`
Default 1, range `1..60`. For each tick: `tick += 1`; recompute season/weather;
each planted plot `progress += growth_step`, and when `progress >= grow_need` the crop is
harvested: `inventory[crop] += harvest_yield`, plot cleared to empty with `progress = 0`,
`harvested += 1`. Each stocked pen with `feed >= feed_per_tick` consumes the feed and adds
`yield` of its product to inventory (`produced += yield`, `produced_total += yield`),
otherwise `feed = 0` and `starved += 1`.
`OK ADVANCE tick=<t> season=<s> weather=<w> harvested=<n> produced=<n> cash=<c>`

### SELL `item=<name> qty=<n>`
Order: missing -> `MISSING_ARG`; non-numeric -> `BAD_TYPE`; qty outside `1..999` -> `RANGE`;
unknown item (not in any base-price table) -> `ERR UNKNOWN_ITEM`;
`inventory[item] < qty` -> `ERR NO_STOCK`.
`OK SELL item=<name> qty=<n> unit=<u> total=<t> cash=<c>`

### FILTER `kind=<crop|animal> [min=<n>] [sort=<id|name|value>] [limit=<k>]`
Defaults `min=0`, `sort=id`, `limit=0` (0 means no limit, max 50). Kind `crop` scans planted
plots (`value = progress`); kind `animal` scans stocked pens (`value = produced`).
Rows kept when `value >= min`. Sort: `id` ascending, `name` ascending then id, `value`
descending then id. Output one `ROW` line per row then `END`.
`ROW id=<id> kind=<crop|animal> name=<name> value=<v>`
`END count=<n> total=<sum>`

### ROLLBACK `steps=<n>`
Range `1..64`; if `steps >= journal depth` -> `ERR ROLLBACK_RANGE`.
Restores the snapshot `steps` positions back and truncates the journal.
`OK ROLLBACK steps=<n> depth=<d> tick=<t> cash=<c>`

### REPORT
Four lines exactly:
```
REPORT tick=<t> season=<s> weather=<w> cash=<c>
STAT plots=<n> planted=<k> ready=<r> mean=<m> median=<md> max=<x>
STAT pens=<n> stocked=<k> starved=<z> produced=<p>
STAT items=<i> qty=<q> value=<v> top=<item|->
END
```
`mean = sum(progress) // planted` (0 when none). `median` of the sorted progress values
(odd -> middle, even -> floor average of the two middles). `value` is the inventory
valuation at current unit prices. `top` is the highest-quantity item, name ascending on tie,
`-` when the inventory is empty.

### EXIT / QUIT
Stops the loop silently, exit code 0.

## Journal

`INIT` pushes snapshot 1. Each mutating command (`PLANT`, `RAISE`, `TEND`, `ADVANCE`,
`SELL`) pushes its post-state snapshot; depth is the snapshot count. `ROLLBACK` restores
the targeted snapshot and truncates the journal to it, so it does not push an extra entry.
Read-only commands (`FILTER`, `REPORT`) never push.

## Error catalogue

`ERR UNKNOWN_COMMAND`, `ERR BAD_TOKEN`, `ERR DUP_KEY`, `ERR BAD_VALUE`, `ERR BAD_TYPE`,
`ERR MISSING_ARG`, `ERR RANGE`, `ERR NO_INIT`, `ERR NO_PLOT`, `ERR NO_PEN`,
`ERR UNKNOWN_CROP`, `ERR UNKNOWN_ANIMAL`, `ERR UNKNOWN_ITEM`, `ERR PLOT_BUSY`,
`ERR PEN_BUSY`, `ERR PEN_EMPTY`, `ERR NO_CASH`, `ERR NO_STOCK`, `ERR ROLLBACK_RANGE`,
`ERR BAD_KIND`, `ERR BAD_SORT`.
