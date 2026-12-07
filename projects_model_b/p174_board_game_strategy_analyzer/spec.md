# Board Game Strategy Analyzer (Model B)

Pure stdin/stdout line protocol. Blank lines are ignored; EOF, `EXIT`, or `QUIT` stop with status 0.
Integers only. Win rate is basis points: `wins * 10000 // games` (`0` when games is `0`).
Malformed input prints one `ERR <CODE>` line and never stops the engine.

Commands:
- `REGISTER id=<id> name=<name> archetype=<AGGRO|CONTROL|ECON|TEMPO> games=<n> wins=<n>`
- `UPDATE id=<id> games=<delta> wins=<delta>` (signed deltas, result must stay valid)
- `REMOVE id=<id>`
- `ROLLBACK n=<count>` (restore the state before the last N mutations)
- `FILTER archetype=<archetype|ALL>` (ranked rows)
- `LEADERBOARD k=<count>` (top K by rate, games, then id)
- `REPORT` (count/games/wins/average/lower-median/best/worst rates)
