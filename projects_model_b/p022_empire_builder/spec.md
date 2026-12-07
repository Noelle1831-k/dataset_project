# Empire Builder — deterministic strategy CLI

All input is line-oriented `COMMAND key=value ...`; blank lines are ignored and `EXIT`, `QUIT`, or EOF stops with status 0. Integer resources are bounded and all failures print one `ERR <CODE>` line without stopping the session.

## Commands
- `INIT gold=G food=F army=A` resets the empire at turn 0, clears buildings and history.
- `BUILD id=ID type=TYPE` constructs a `farm`, `mine`, or `barracks`; repeating the same id and type upgrades it through level 3.
- `RECRUIT n=N` spends 2 gold and 1 food per requested unit and adds barracks-trained bonus units.
- `RAID target=NAME units=N` resolves a deterministic raid: `power = units*3 + barracks*15`, `defense = 25 + (char_sum(target)*17 + len(target)*31) % 150`; power strictly greater than defense wins.
- `STEP turns=N` advances 1-10 turns, collecting farm/mine output and charging `army//20` food upkeep. A shortage costs `max(1, army//10)` troops and increments alerts.
- `ROLLBACK n=N` restores the snapshot preceding the last N successful mutations and discards that history suffix.
- `REPORT mode=state|stats|rank|filter` prints state, statistical rollups, a top-K building table (`top=`), or predicate-filtered buildings (`type=`, `min_level=`).
- `EXIT` ends the process.

## Arithmetic and errors
Scores, costs, loot, median, and percentile values use non-negative integer floor division only. Ties sort by ascending id. Error codes are `SYNTAX`, `ARG`, `UNKNOWN`, `STATE`, `CONFLICT`, `LIMIT`, `RESOURCE`, `NOT_FOUND`, and `EMPTY`; every error keeps exit code 0.
