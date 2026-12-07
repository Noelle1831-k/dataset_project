# Virtual Ninja Warrior - Model B CLI

Pure stdin -> stdout, one command per line. Blank lines are ignored; `EXIT`, `QUIT`, or EOF end with status 0.
All arithmetic is exact integer arithmetic. Errors print `ERR <CODE>` and never terminate the session.

## Commands
- `REGISTER <id> <name> <hp> <stamina> <stealth>`: add a unique ninja. hp 1..100, stamina/stealth 0..100. Initial score/missions are zero.
- `UPDATE <id> <hp> <stamina> <stealth>`: replace vitals. hp 0..100, others 0..100. hp 0 means DOWN.
- `REMOVE <id>`: delete a ninja.
- `MOVE <id> <distance>`: distance 1..1000. Cost is ceil(distance/5) stamina; hp fatigue is distance//50; score gain is 2*distance + stealth//10; missions increments.
- `ROLLBACK <n>`: undo the last n successful mutations (not itself). n must not exceed history.
- `FILTER <min_score> <ANY|ACTIVE|DOWN>`: matching roster sorted by score descending then id ascending.
- `RANK <k>`: top k by score descending, missions descending, id ascending.
- `REPORT`: roster statistics using floor means, lower median, nearest-rank p90, and outlier count above twice the mean.
- `EXIT` / `QUIT`: stop.

## Status and tiers
`ACTIVE` when hp > 0, otherwise `DOWN`. Tiers: GENIN 0..49, CHUNIN 50..99, JONIN 100..199, MASTER 200+.

## Error codes
`UNKNOWN_CMD`, `ARGS`, `NUMBER`, `RANGE`, `ID`, `NAME`, `EXISTS`, `NOT_FOUND`, `DOWN`, `NO_STAMINA`, `STATUS`, `EMPTY`.
