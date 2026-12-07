# Space Exploration Simulator — CLI Protocol

Deterministic, tick-based empire simulation. Pure stdin -> stdout. Blank lines are
ignored; `QUIT` and EOF terminate with exit code 0. Every invalid input prints a
single `ERR <CODE>` line and the session continues.

## Fixed universe catalog

Planets (id, name, distance, defense, yield):

| id | name   | dist | def | yield |
|----|--------|------|-----|-------|
| 1  | Terra  | 5    | 20  | 40    |
| 2  | Mars   | 8    | 35  | 60    |
| 3  | Kepler | 14   | 55  | 90    |
| 4  | Nova   | 21   | 80  | 130   |
| 5  | Orion  | 30   | 120 | 200   |
| 6  | Void   | 42   | 180 | 300   |

Ship classes (cost, hull, power):
`SCOUT` 100/20/8, `CRUISER` 250/45/20, `HAULER` 180/60/5, `DREADNOUGHT` 600/120/55.

Techs: `PROPULSION` (cost 60*tier, +2 ship power per level),
`WEAPONS` (cost 90*tier, +3 power per level),
`SHIELDS` (cost 75*tier, +15 hull per level, applied retroactively to all ships).

Derived ship values: `power = base_power + weapons*3 + propulsion*2`,
`hull_max = base_hull + shields*15`.

## Commands

- `INIT <credits> <fuel>` — reset the empire (credits/fuel in 0..1000000), tick 0, clear undo stack.
  -> `OK INIT credits=<c> fuel=<f>`
- `BUILD <ship_id> <CLASS>` — id 1..100000 unique; class uppercase; pay class cost.
  -> `OK BUILD id=<id> class=<CLASS> credits=<c>`
- `RESEARCH <tech_id> <tier>` — tech 1..3, tier must equal current level+1, pay 60/90/75 * tier.
  -> `OK RESEARCH tech=<NAME> level=<lvl> credits=<c>`
- `COLONY <planet_id> <ship_id> <pop>` — pop 1..500, planet uncolonised, ship alive,
  pay supply `40 + pop*5` credits and fuel `distance + (pop+9)/10` (integer division).
  -> `OK COLONY planet=<NAME> pid=<pid> pop=<pop> credits=<c> fuel=<f>`
- `RAID <planet_id> <ship_id>` — planet must not be owned; pay fuel `distance/2 + 1`.
  Attack `power` vs `defense`. Win (`attack >= defense`): reward `yield*2` credits,
  hull damage `defense/4`. Lose: hull damage `defense-attack`. Hull <= 0 destroys the ship.
  -> `OK RAID planet=<NAME> result=<WIN|LOSE> damage=<d> reward=<r> credits=<c> ship=<ALIVE|DESTROYED>`
- `UNDO` — restore the snapshot taken before the last successful mutation.
  -> `OK UNDO tick=<t> credits=<c> ships=<n> colonies=<n>`
- `QUERY <kind> ...` — kinds: `SHIPS` (`[CLASS <C>]` or `[TOP <k>]`), `COLONIES`,
  `PLANETS`, `TECHS`. Each answer ends with `TOTAL <n>`.
  - `SHIP <id> <CLASS> <hull> <power>` sorted by power desc, then id asc.
  - `COLONY <pid> <NAME> <pop> <income>` sorted by income desc, then pid asc.
  - `PLANET <pid> <NAME> <dist> <def> <yield> <FREE|COLONY>` sorted by pid asc.
  - `TECH <tid> <NAME> <level> <bonus>` sorted by tid asc.
- `STATS` — one line with tick, credits, fuel, ships, colonies, pop, income, tech,
  power, score. Score = credits + colonies*100 + pop*10 + tech_sum*50 + total_power*20.

## Tick and income

Every successful BUILD/RESEARCH/COLONY/RAID advances `tick` by 1. Colony income
`sum(yield*pop/100)` is credited after the transition. UNDO restores tick, credits,
fuel and all entities exactly (the undo stack itself is popped, not restored).

## Errors

`ERR SYNTAX` (unknown verb / arity), `ERR ARG` (bad or out-of-range integer),
`ERR STATE` (command before INIT), `ERR CLASS`, `ERR PLANET`, `ERR DUP` (ship id),
`ERR NOENT` (missing ship), `ERR EXISTS` (planet already colonised),
`ERR SEQ` (non-sequential research), `ERR CREDITS`, `ERR FUEL`, `ERR LIMIT`,
`ERR QUERY`, `ERR HISTORY`. Output always uses exit code 0.
