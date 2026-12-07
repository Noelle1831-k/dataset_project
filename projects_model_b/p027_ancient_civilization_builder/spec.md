# Ancient Civilization Builder (Model-B spec)

Deterministic stdin -> stdout simulation. Every command is a single line of
space separated `key=value` fields after a verb. Blank lines are ignored.
`EXIT`, `QUIT` or EOF terminate with status 0. All failures print
`ERR <CODE>` and keep the process alive; no command ever aborts the run.

## Commands

- `INIT [era=1..3] [food=N] [wood=N] [stone=N] [gold=N]`
  Reset the civilization and clear the transaction journal. Defaults:
  era=1, food=120, wood=80, stone=60, gold=40.
- `BUILD id=<id> type=housing|temple|marketplace`
  Pay the level-1 cost, insert the structure (max 48), recompute happiness.
- `UPGRADE id=<id>`
  Pay `base_cost * (level+1)`, raise the level by one (max level 9).
- `DEMOLISH id=<id>`
  Remove the structure and refund half of its base cost (floor).
- `TICK [n=1..200]`
  Advance n turns: production, food consumption, famine, happiness, era gates.
- `ROLLBACK [n=1..64]`
  Restore the state captured before the last n mutations.
- `QUERY [type=T] [min_level=N] [sort=id|level|score|output]
  [order=asc|desc] [k=1..64] [mode=report]`
  List structures, or emit the statistical report when `mode=report`.
- `EXIT` / `QUIT` stop the session.

## Integer model

- Per-turn production of a structure:
  `base_prod[type] * level * era_bp // 10000` per resource, floored.
- Population: `capacity[type] * level` summed over all structures.
- Food need per turn: `(population + 2) // 4`; food shortage is famine.
- Happiness: `50 + temple_levels*6 + market_levels*3 - famine*10
  - max(0, population-40)//10`, clamped to 0..100.
- Civilization score: `sum(value[type]*level) + resource_total//10
  + happiness//2`.
- Era gates: score >= 250 -> bronze, score >= 700 -> iron.
- Mean/median use non-negative floor division; p95 is nearest-rank.

## Output

`STATE`-like single lines for mutations (`BUILD id=.. type=.. level=..` plus
resource totals), `EVENT turn=.. kind=famine|era ..` for tick events,
`ROW id=.. type=.. level=.. output=.. value=..` for query rows, and
`REPORT turn=.. era=.. ...` plus `METRIC ...` for the report mode.
