# BattleZone Model-B CLI Specification

The engine is a deterministic turn-based tank-arena simulator. It reads one
command per line from stdin and writes canonical result lines to stdout. Blank
lines are ignored. Unknown or malformed commands emit `ERR <CODE>` and do not
change state. `EXIT`, `QUIT`, or EOF exits with code 0.

## Commands

- `INIT size=<2..200>` resets the arena, tanks, turn counter and journal.
- `REGISTER id=<token> kind=<light|medium|heavy> x=<int> y=<int>` spawns a tank.
- `MOVE id=<token> dx=<int> dy=<int>` moves within the tank's Manhattan speed and
  clamps at arena borders; a zero move is rejected.
- `FIRE id=<token> target=<token>` fires when Manhattan range is at most 6.
  Damage is `power + 2*(6-distance)`; a destroyed target grants the attacker
  `100 + target.max_hp` score, otherwise the attacker gains the damage value.
- `FILTER kind=<kind>` lists living tanks of that kind by id. `FILTER alive=true`
  lists every living tank. Unknown kinds or malformed booleans are errors.
- `UNDO steps=<int>` restores snapshots recorded before successful mutations.
- `REPORT mode=summary` prints arena/statistics rollups; `REPORT mode=ranking
  top=<1..10>` prints a multi-key leaderboard (kills, score, hp, id).

Tank profiles are integer-only: light hp=60 power=12 speed=3; medium hp=90
power=18 speed=2; heavy hp=140 power=26 speed=1.

## Output and errors

Successful commands print `OK ...` (filter/ranking add entity lines first).
Errors are `ERR NO_ARENA`, `ERR BAD_SYNTAX`, `ERR BAD_ARG`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR DEAD`, `ERR SELF`, `ERR RANGE`, `ERR BAD_MOVE`,
`ERR NO_HISTORY`, or `ERR UNKNOWN_CMD`. No timing, randomness, files or floats
are used; all metrics are exact integers.
