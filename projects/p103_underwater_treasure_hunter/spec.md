# Underwater Treasure Hunter

Deterministic stdin-to-stdout expedition simulator. Every line is one command;
blank lines are ignored. `QUIT` or EOF exits with code 0. All protocol errors
print one `ERR <CODE>` line and leave the state unchanged.

## Commands
- `INIT <oxygen> <capacity>` resets the expedition. Both integers must be in
  `1..1000000`. Outputs `OK INIT oxygen=<o> capacity=<c>`.
- `DIVE <site-id>` moves to a site. Oxygen cost is `depth / 10 + hazard` using
  non-negative integer division. Outputs `OK DIVE <site> oxygen=<left>`.
- `SCAN` reveals the first hidden treasure at the current site, in treasure-id
  order. Cost is `2 + hazard`. Outputs `OK SCAN <treasure> oxygen=<left>`.
- `COLLECT <treasure-id>` collects a revealed treasure at the current site.
  Cost is `(weight + 1) / 2`; capacity is checked against total weight.
  Outputs `OK COLLECT <id> value=<v> oxygen=<left> used=<w>`.
- `UNDO` restores the state immediately before the latest successful DIVE,
  SCAN or COLLECT. Outputs `OK UNDO actions=<ops> oxygen=<left>`.
- `QUERY STATUS|SITES|SITE <id>|TREASURE <id>|INVENTORY` prints deterministic
  state views. Unknown forms produce `ERR ARG`.
- `RANK [k]` ranks revealed, uncollected treasures by value descending, weight
  ascending and id ascending. Default k is 3. First line `RANK <count>`, then
  `# id value weight site` rows.
- `STATS` prints counters, inventory totals, integer mean and median values,
  visited-site count and the best collected treasure.

## Fixed map
Sites S1..S5 have depths 20,45,70,90,30 and hazards 1,2,3,4,0.
Treasures: T01 S1 120/4, T02 S1 80/2, T03 S2 300/7, T04 S2 150/3,
T05 S3 500/10, T06 S3 210/5, T07 S4 800/15, T08 S4 400/8,
T09 S5 60/1, T10 S5 300/6, T11 S4 300/7.

## Error codes
NO_INIT, CMD, ARG, SITE, ID, NO_SITE, HIDDEN, COLLECTED, OXYGEN,
CAPACITY, EXHAUSTED, NO_HISTORY.
