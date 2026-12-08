# Sharpshooter Defense - Model B specification

Pure stdin/stdout, one command per line. Blank lines are ignored. `EXIT` or `QUIT`
stops with status 0. All arithmetic is exact integer arithmetic.

## Rifles
| code | damage | magazine | range |
|------|--------|----------|-------|
| M24 | 18 | 12 | 55 |
| AWM | 30 | 8 | 75 |
| BARRETT | 42 | 5 | 92 |

Shot damage = rifle damage + rifle damage * skill // 100.
Breach damage = 5 + remaining hp // 10, subtracted from base hp (floored at zero).

## Commands
- `INIT <base_hp 1..9999> <max_ticks 1..500>` resets registry, journal and clock.
- `REGISTER <id> <lane 1..5> <M24|AWM|BARRETT> <skill 1..100>` creates a sniper.
- `SPAWN <id> <lane 1..5> <hp 1..300> <speed 1..30> <reward 1..500>` creates an enemy at progress 0.
- `ENGAGE <sniper_id> <enemy_id>` fires one round. Sniper and enemy lanes must match,
  enemy progress must be <= rifle range, and ammo must remain. A successful command
  always consumes one round. Enemy hp is reduced; at hp <= 0 it is eliminated and
  the sniper receives the enemy reward.
- `STEP <ticks 1..50>` advances every active enemy by `speed` per tick. At progress
  >= 100 the enemy breaches, damages the base and becomes inactive. Total ticks may
  not exceed max_ticks.
- `REPORT SUMMARY` prints squad metrics.
- `REPORT RANK <topk 1..50>` sorts snipers by score desc, kills desc, id asc.
- `REPORT FILTER SNIPER <lane 0..5> <min_score> <id|score|kills|ammo> <limit>`
- `REPORT FILTER ENEMY <lane 0..5> <min_hp> <id|hp|progress|lane> <limit>`
  Filter entries are active only. Non-id sort keys descend; ties use id ascending.
- `ROLLBACK <n 1..200>` restores the state before the last n successful mutations.

## Output forms
Successful mutations begin with `OK <COMMAND> ...`; reports begin with `REPORT`.
Lists are comma separated inside brackets, for example
`entries=[S:a:1:10:1:11,E:x:2:60:0]`.
Invalid input prints one `ERR <CODE>` line and leaves state unchanged. Exit code is 0.
Codes: SYNTAX, BAD_ARG, BAD_ID, DUP_ID, NOT_INIT, NOT_FOUND, BAD_RIFLE, NO_AMMO,
OUT_OF_RANGE, LANE_MISMATCH, TARGET_DOWN, TICK_LIMIT, BAD_ROLE, BAD_SORT, ROLLBACK_RANGE, UNKNOWN_CMD.
