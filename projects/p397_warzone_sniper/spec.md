# Warzone Sniper CLI Specification

All input is read line by line from stdin. Blank lines are ignored, and `QUIT` or EOF exits with status 0. Commands are case-insensitive; identifiers are case-sensitive. Every malformed command prints one `ERR <CODE>` line and leaves state unchanged.

## State

A mission starts only after `INIT`. It contains wind (-20..20), visibility (1..100), ten rounds of ammunition, alert level, mission score, shot/hit counters, and up to 64 targets. A target has an identifier (1..16 letters, digits, `_` or `-`), priority (1..100), distance in metres (1..1500), value (0..10000), and status ACTIVE or NEUTRALIZED. Alert level 5 makes the mission FAILED until an undo restores an earlier state.

## Commands

- `INIT <wind> <visibility>` — resets targets, counters, ammunition and history; prints `OK INIT wind=<w> vis=<v> ammo=10 alert=0 score=0`.
- `ADD <id> <priority> <distance> <value>` — creates an ACTIVE target; prints `OK ADD <id>`.
- `UPDATE <id> <priority> <distance> <value>` — changes an ACTIVE target; prints `OK UPDATE <id>`.
- `SHOT <id>` — consumes one round. Drift is `abs(wind)*distance//100`; visibility bonus is `visibility//4`; a hit needs effective range `distance+drift-bonus <= 1000` and distance <= 1200. A hit awards `max(0, value+priority*10-distance//10-abs(wind)*5)` points, lowers alert by one to a floor of zero, and neutralizes the target. A miss raises alert by one and deducts 25 points to a floor of zero. Output is `HIT ...` or `MISS ...`, always ending with `ammo=<n> alert=<n> score=<n> failed=<0|1>`.
- `UNDO <n>` — restores the state before the last n successful state changes; prints `OK UNDO <n> score=<s> ammo=<a> alert=<a> failed=<0|1>`.
- `QUERY <k> <maxDistance> <minPriority>` — ranks matching ACTIVE targets by descending score `priority*1000+value*2-distance`, then priority, value, ascending distance and identifier. Prints `RESULT <count>` followed by `RANK <position> <id> <score>` lines.
- `STATS` — prints a `STATS` summary line and an `AGG` aggregate line with integer means, median distance and the best active identifier.

## Error Codes

`SYNTAX`, `CMD`, `ARGS`, `RANGE`, `ID`, `DUP`, `FULL`, `NOINIT`, `NOTFOUND`, `STATE`, `NOAMMO`, `FAILED`, `HISTORY`.
