# Restaurant Manager — deterministic CLI engine

Pure stdin -> stdout line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
Money is always integer cents, capacity is integer milliseconds, all division is
floor division on non-negative values. Errors print exactly `ERR <CODE>` and never
abort the loop.

## State

* `cash` (cents), `stock` (ingredient units), `tick`, `revenue`, `plates`, `cost`.
* Menu dishes: `name` (letters/underscore, 1..16 chars), `price` (cents),
  `units` (ingredient units per plate), `prep_ms` (prep milliseconds), plus
  per-dish `plates`, `revenue`, `cost`.
* Staff: integer `id`, `skill` 0..100, `wage` cents per tick.
* Ingredient unit cost is the constant 180 cents. Prep capacity per tick is
  `500 + 10 * sum(skill)` milliseconds.

## Commands

| Command | Meaning |
|---|---|
| `INIT <cash> <stock>` | reset everything (cash 0..1e9, stock 0..1e6), clears history |
| `BUY <qty>` | buy qty units at 180 cents each (1..1000), requires cash |
| `DISH <name> <price> <units> <prep_ms>` | create or update a menu dish (upsert) |
| `STAFF <id> <skill> <wage>` | hire or retrain staff member (upsert) |
| `SERVE <dish> <plates>` | serve plates: needs stock and prep capacity |
| `STEP` | close the tick: pay wages, 10% spoilage, tick += 1 |
| `DROP <dish>` | remove a dish from the menu (its history stays in totals) |
| `UNDO [n]` | restore the state n steps back (default 1, max 64) |
| `RANK <k>` | top-k dishes by net profit, ties by name ascending |
| `STATS` | aggregate report (cash, tick, counts, mean/median price, top dish) |

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR LIMIT`, `ERR NO_INIT`, `ERR NO_DISH`, `ERR STOCK`,
`ERR CAPACITY`, `ERR CASH`, `ERR NO_UNDO`.

`SERVE` requires `units * plates <= stock` and `prep_ms * plates <= capacity`.
Net profit of a dish is `revenue - cost` where cost is `units * 180` per plate.
