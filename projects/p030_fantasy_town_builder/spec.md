# Fantasy Town Builder — CLI specification

All input is line-oriented stdin. Blank lines are ignored, `QUIT` or EOF exits 0.
Errors are printed to stdout as `ERR <CODE>` and never terminate the process.

## State and resources

`INIT <gold> <wood> <mana> <max_turns>` resets the town. Each value is a
non-negative integer (resources at most 1,000,000,000 and turns from 1 to 100,000).
The town starts with 10 population, 50 happiness, turn 0, and no buildings.
INIT clears undo history and prints `OK INIT`.

Building types and base costs (gold, wood, mana):

| type | cost | gold/tick | mana/tick | happiness | housing | score |
|---|---|---|---|---|---|---|
| house | 40, 20, 0 | 2 | 0 | +1 | +3 | 30 |
| shop | 60, 15, 10 | 6 | 0 | 0 | 0 | 45 |
| tavern | 50, 25, 5 | 4 | 0 | +2 | 0 | 50 |
| shrine | 30, 10, 30 | 0 | 5 | +3 | 0 | 60 |
| park | 20, 30, 0 | 0 | 0 | +4 | 0 | 25 |

Wood upkeep is one unit per building level each tick. Slot numbers are 1..12,
and every slot holds at most one building. Levels start at 1 and cap at 3.

## Commands

- `BUILD <id> <type> <slot>` — creates a building. IDs are positive integers,
  unique in the town. Cost is paid once. Prints `OK BUILD <id>`.
- `UPGRADE <id>` — raises level by one. Cost is the type base cost multiplied by
  the new level. Prints `OK UPGRADE <id> <level>`.
- `DEMOLISH <id>` — removes a building and refunds half of its total spent
  cost, using floor division. Prints `OK DEMOLISH <id> <refund>`.
- `TICK <n>` — advances 1..1000 turns atomically. Each turn: population grows
  by one when happiness is at least 60 and capacity allows, or shrinks by one
  when happiness is below 40 (never below 1); happiness is recomputed; gold and
  mana are produced with a `(50+happiness)` percent multiplier; wood production
  minus upkeep must be affordable. Prints
  `OK TICK <n> G <gold> W <wood> M <mana> P <population> H <happiness>`.
- `QUERY <type|ALL> <min_level>` — prints `OK QUERY <count>` and then one
  `B <id> <type> <slot> <level> <score>` line per match, ordered by id.
- `RANK <k>` — prints `OK RANK <count>` and up to k
  `<position> <id> <score>` lines, sorted by score descending then id ascending.
- `STATS` — prints resource totals, turn, population, happiness, building count,
  average level (floor), total score, top score and quest count.
- `STATE` — prints `OK STATE`, a `RES ...` line, `TURN ...`, `POP ...`,
  `HAPPY ...`, `BUILDINGS ...`, then every building ordered by id.
- `UNDO` — restores the town before the most recent successful state-changing
  command (BUILD, UPGRADE, DEMOLISH or TICK). Prints `OK UNDO`.

Successful state-changing commands push a compact full-state snapshot. Failed
commands never change state. History keeps at most 32 snapshots.

## Scores and quests

A building score is its type base score plus 10 per level plus 8 for every
orthogonally adjacent park (slot difference of one, or slot 12 next to 1).
Quest count is the number of satisfied goals: at least 3 buildings, population
20, happiness 70, turn 10, and gold 200.

## Error codes

`NO_INIT`, `ARG`, `TYPE`, `SLOT`, `DUP`, `RESOURCE`, `NOTFOUND`, `MAXLEVEL`,
`LIMIT`, `EMPTY`, `CMD`.
