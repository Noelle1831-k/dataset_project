# Strategic Conqueror (Model-B)

Deterministic stdin/stdout strategy engine. Every command is a single blank-line-separated
record of space-separated `key=value` fields. Commands are case-insensitive; keys are
lower-case. Blank lines are ignored. Invalid input prints `ERR <CODE>` and never exits
non-zero.

## Commands
- `INIT regions=<1..60> gold=<0..1e9> troops=<0..100000> [capacity=<...>]`
  Replaces the world with a deterministic roster. Terrain cycles plain, forest, hill,
  mountain. `value=40+((id*37)%160)`, `defense=20+((id*53)%130)`. Region 1 starts owned
  by the empire; every eleventh region is enemy; the rest are neutral.
- `MARCH region=<id> troops=<1..army>` Attacks one non-empire region. Attack power is
  `troops*100`; defence power is `defense*terrain_bp//100` plus 50 for enemy owners.
  Strictly greater attack power captures the region. Losses are `defpower//100+1`
  capped at committed troops, and capture spoils are `value*2` gold.
- `RECRUIT troops=<n>` Adds troops at 3 gold each, respecting capacity.
- `ROLLBACK steps=<n>` Restores a prior full snapshot (registry, army, gold, turn).
- `FILTER [terrain=...] [owner=...] [min_value=...] [max_defense=...]
  [sort=value|defense|id] [order=asc|desc] [top=<n>]` Prints matching regions sorted
  with id as a deterministic tie-breaker, then a count/total summary.
- `REPORT` Prints empire aggregates and the top three owned regions by value.
- `EXIT` / `QUIT` stop with status 0; EOF also stops.

## Arithmetic
All values are signed 64-bit integers. No floating point, clocks, randomness, or files
are used. A non-negative integer floor division is used for defence and losses.
