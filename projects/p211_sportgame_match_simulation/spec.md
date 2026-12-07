# SportGame Match Simulation — CLI protocol

Deterministic, turn based match engine. Pure stdin -> stdout. Blank lines are
ignored, `QUIT` or EOF terminates with exit code 0. Every malformed request
prints exactly one line `ERR <CODE>` and keeps the process alive.

## Commands

- `INIT <SPORT> <HOME> <AWAY> <VENUE> <WEATHER> <TICKS>`
  SPORT in SOCCER/BASKET/HOCKEY, VENUE in HOME/AWAY/NEUTRAL, WEATHER in
  CLEAR/RAIN/WIND, TICKS in 1..60. Names are 1..12 chars alnum/underscore.
- `SIGN <TEAM> <NAME> <ATTACK> <DEFENSE> <STAMINA>`
  TEAM is a name of one of the two squads, ATTACK/DEFENSE in 1..99,
  STAMINA in 0..100, at most 5 players per squad, unique player names.
- `ACT <TEAM> <ACTION>` with ACTION in ATTACK/DEFEND/PRESS/REST.
  Plays one tick: deterministic LCG roll, power comparison, scoring,
  stamina drain/recovery, momentum drift, event log entry.
- `UNDO` restores the state before the most recent ACT.
- `STATE` prints `STATE tick=.. home=..:.. away=..:.. momentum=.. weather=.. venue=.. players=..`
- `QUERY SCORE | TICKS | PLAYER <name> | ROSTER <team> | EVENTS <n>`
- `RANK <k>` top k players by points, then attack, then name.
- `STATS` aggregate report: margin, leader, total points, integer mean and lower
  median of the per-player scoring column, and the best scorer name.

## Error codes

NOINIT, INIT, SPORT, VENUE, WEATHER, TICKS, NAME, TEAM, ACTION, PLAYER,
DUP, FULL, ATTR, ARGS, SUB, RANGE, FINISHED, UNDO, UNKNOWN.
