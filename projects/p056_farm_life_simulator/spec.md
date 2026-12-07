# Farm Life Simulator

Deterministic stdin/stdout farm simulation. Blank lines are ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic. Errors print one `ERR <CODE>` line and keep the process alive.

## Commands

- `INIT <cash> <energy> <season>` resets day 0, stock and history. Season is SPRING, SUMMER, AUTUMN or WINTER. cash/energy are non-negative integers.
- `PLANT <crop> <qty>` buys seed and creates one crop batch. Crops: WHEAT cost 2/grow 3/yield 4, CARROT cost 3/grow 4/yield 5, CORN cost 5/grow 5/yield 8. Costs cash and one energy per unit.
- `STEP <days>` advances 1..60 days. Weather cycles SUNNY, CLOUDY, RAIN, STORM. Crops gain 1 growth in SUNNY/CLOUDY, 2 in RAIN, 0 in STORM. Seasons advance every 30 days. Animals age; mature animals produce EGG/MILK/WOOL on their interval. Energy regenerates +3/day up to 200.
- `HARVEST <crop_id>` removes a mature crop and adds its full projected yield to stock.
- `BUY <animal> <qty>` buys CHICKEN (8), COW (20) or SHEEP (15) as one livestock batch.
- `SELL <good> <qty>` sells stock at the current integer market price.
- `UNDO` restores the state before the most recent PLANT/STEP/HARVEST/BUY/SELL.
- `STATE` prints farm status, counts and all goods.
- `QUERY CROPS [READY|GROWING]`, `QUERY ANIMALS [YOUNG|PRODUCING]`, `QUERY INVENTORY`, `QUERY MARKET`.
- `STATS` prints totals, net worth and ranking summaries.
- `QUIT` exits 0.

## Output conventions

Successful commands print `OK ...`. Query rows start with CROP, ANIMAL, GOOD or MARKET.
Ranking is deterministic: value descending, then id/name ascending.
Errors: ARGS, NO_INIT, UNKNOWN, CASH, ENERGY, CAPACITY, NOT_FOUND, NOT_READY, STOCK, NO_HISTORY.
