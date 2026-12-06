# Space Colony Manager — CLI Specification

Deterministic stdin/stdout simulation. Blank lines are ignored. Unknown or malformed
commands print `ERR <CODE>` and continue with exit code 0. `QUIT` and EOF exit 0.

## State
Planets: `MARS` (MINE +2 output/level), `EUROPA` (LAB +2), `TITAN` (REACTOR +2).
Initial colony: credits/alloys supplied by INIT, energy 30, food 20, science 0,
population 4, base habitat capacity 4, turn 0.

Structure types and build costs (credits, alloys): HAB(30,10), LAB(40,15),
MINE(35,20), REACTOR(45,25), FARM(25,10). Upgrade costs multiply the type's
base upgrade cost by the current level. Max level 5, max 12 structures.

## Commands
- `INIT <planet> <credits> <alloys>` — reset colony and history. Credits/alloys
  must be integers in 0..100000000.
- `BUILD <type>` — add a level-1 structure if resources and capacity allow.
  Prints `BUILT <id> <TYPE> lvl=1 credits=<n> alloys=<n>`.
- `UPGRADE <id>` — raise a structure by one level after paying its cost.
  Prints `UPGRADED <id> <TYPE> lvl=<n> credits=<n> alloys=<n>`.
- `DEMOLISH <id>` — remove a structure, recovering half build credits and one
  third build alloys (floor). Prints `REMOVED ... capacity=<n>`.
- `STEP <ticks>` — simulate 1..50 ticks as one undoable batch.
- `UNDO` — restore the state before the most recent successful mutation.
- `REPORT [type|ALL]` — filtered listing ranked by level desc, output desc, id asc.

## Tick model
For each tick: gross outputs come from all structures. Energy upkeep is the sum
of all levels. If stored energy plus reactor output is below upkeep, production
except energy is halved (integer floor) and energy becomes 0; otherwise energy
becomes stored+reactor-upkeep. Credits grow by `pop/2 + 1` (floor). Food is then
produced and consumed by population. With enough food, population grows by one on
even turns up to capacity; otherwise food becomes 0 and population falls by one
(minimum 1). Turn advances after each tick.

## Errors
`ERR NO_INIT`, `ERR CMD`, `ERR ARG`, `ERR PLANET`, `ERR TYPE`, `ERR FUNDS`,
`ERR ID`, `ERR LEVEL`, `ERR CAPACITY`, `ERR TICKS`, `ERR NO_UNDO`.
