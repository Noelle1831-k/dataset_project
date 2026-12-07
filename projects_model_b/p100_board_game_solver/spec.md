# Board Game Solver (Model B)

Deterministic stdin/stdout tactical-board language. Every non-blank line is one
command of the form `VERB key=value ...`. Blank lines are ignored; `EXIT`,
`QUIT` and EOF terminate with status 0.

## Commands

- `INIT rows=1..20 cols=1..20 budget=0..1000000000 limit=0..100000 goal_r=.. goal_c=..`
  Resets units, energy, tick and undo history. Missing keys use 5,5,100,10,0,0.
  Goal coordinates are board bounds checked.
- `ADD id=WORD team=RED|BLUE r=.. c=.. power=0..10000 cost=0..1000`
  Registers one unique unit on an empty tile; maximum 64 units.
- `MOVE id=WORD dr=-3..3 dc=-3..3`
  Moves one unit; dr/dc cannot both be zero. Target must be in bounds and empty,
  remaining energy must cover cost, and tick must be below limit. The first unit
  entering the goal claims it for its team.
- `FILTER [team=..] [min_power=..] [max_power=..] [claimed=0|1]`
  Lists matching units by ascending id.
- `RANK [k=1..20]`
  Lists the best k units by score descending, power descending, id ascending.
- `REPORT` or `REPORT id=WORD`
  Reports aggregate board metrics or one unit detail.
- `UNDO [n=1..64]`
  Restores the snapshot n successful mutations earlier.

A unit score is `max(0, power*100 + (claimed ? 1000 : 0) - distance*5)`.
Errors print `ERR <CODE>` and always leave process exit status 0. Successes print
canonical uppercase records with integer fields only.
