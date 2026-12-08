# Strategic Armada (Model-B)
Pure stdin/stdout deterministic fleet strategy engine. Blank lines are ignored; `EXIT`/`QUIT` emits `BYE`; EOF exits 0. Invalid input prints `ERR <CODE>` and never aborts.

## State
A fleet starts with 6000 credits and 4000 fuel. Every successful mutation advances `turn` by one. Up to 64 ships are indexed by unique identifier. Classes: scout, frigate, cruiser, dread.

## Commands
- `REGISTER <id> <class> <attack> <shield> <speed>` -- cost = factor*(4 attack+3 shield+2 speed), hull = 80+2 shield.
- `UPGRADE <id> <attack|shield|speed> <delta>` -- caps attack/shield 300 and speed 80; costs factor*delta*(6/5/4).
- `DEPLOY <id> <sector 1..12> <threat 0..5>` -- ready ship only; fuel cost speed*3+threat*10.
- `ENGAGE <attacker> <target>` -- deployed ships in the same sector; integer damage and counter-damage.
- `ROLLBACK <steps>` -- restore snapshots recorded before the last successful mutations.
- `FILTER [class=..] [minAttack=..] [maxHull=..] [sort=attack|shield|speed|hull|id] [desc=0|1] [limit=..]`
- `REPORT` -- fleet counts, integer attack statistics, outliers, and top three leaderboard.
