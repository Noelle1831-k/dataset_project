# War Front — Deterministic Strategy CLI

Pure stdin -> stdout line protocol. Blank lines are ignored; `EOF`, `EXIT` and
`QUIT` terminate with status 0. Every invalid input yields one `ERR <CODE>` line
and keeps the process alive. All arithmetic is exact non-negative integer math.

## Units

A unit is `id` (1..8 chars, `A-Z0-9-`, uppercase), `kind` (INFANTRY, ARMOR,
ARTILLERY, RECON), `strength` and `supply` in `0..10000`, `front` (`-` while in
reserve), and `status` (RESERVE, DEPLOYED, DESTROYED).

`power = (strength*3 + supply*2 + bonus) // 5`
bonus: INFANTRY 100, ARMOR 160, ARTILLERY 140, RECON 80.
Mobilization cost: INFANTRY 5, ARMOR 12, ARTILLERY 9, RECON 4.

## Commands

| Command | Success output |
|---|---|
| `REGISTER id kind strength supply` | `OK REGISTER <id> <power>` |
| `MOBILIZE id front` | `OK MOBILIZE <id> <front> <supply_left>` |
| `ENGAGE front intensity(1..500)` | `OK ENGAGE <front> <WIN\|LOSS> <attack> <defense> <damage>` |
| `ROLLBACK` | `OK ROLLBACK <history_left>` |
| `FILTER [kind=..] [front=..] [min_power=..] [max_power=..] [status=..] [id=..]` | `UNIT <id> <kind> <str> <sup> <front> <status> <power>` per row, `NONE` if empty |
| `LEADERBOARD k(1..100)` | `RANK <n> <id> <power>` per row, `NONE` if empty |
| `STATS` | `STATS units=.. deployed=.. reserve=.. destroyed=.. fronts=.. total_power=.. mean_power=.. median_power=.. max_power=..` |

`EXIT` / `QUIT` end the session silently.

## Engagement rules

Deployed, non-destroyed units on the target front are pooled. `attack` is the
sum of their powers, `defense = intensity * 100`. Victory when
`attack >= defense`. Damage: `intensity // 3` on victory, `intensity // 2 + 1`
on loss. Supply drain: `intensity // 4 + 1` (capped by remaining supply).
A unit reaching strength 0 becomes DESTROYED, leaves its front and is excluded
from STATS and LEADERBOARD.

## Journal

Every mutation (`REGISTER`, `MOBILIZE`, `ENGAGE`) first pushes a full registry
snapshot (units, registered and destroyed counters). `ROLLBACK` restores the
latest snapshot and drops it. History is capped at 64 snapshots.

## Error codes

`ERR SYNTAX`, `ERR UNKNOWN_COMMAND`, `ERR BAD_ID`, `ERR BAD_KIND`,
`ERR BAD_NUMBER`, `ERR BAD_FRONT`, `ERR BAD_FILTER`, `ERR DUP_ID`,
`ERR CAPACITY`, `ERR NOT_FOUND`, `ERR DESTROYED`, `ERR SUPPLY_LOW`,
`ERR EMPTY_FRONT`, `ERR EMPTY_JOURNAL`.
