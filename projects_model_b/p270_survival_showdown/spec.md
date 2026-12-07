# Survival Showdown — Model-B Deterministic Arena Engine

## Protocol
The engine reads UTF-8 lines from standard input and writes canonical lines to standard output. Blank lines and text after `#` are ignored. Commands are case-insensitive and arguments are `key=value` tokens. Invalid input prints exactly `ERR <CODE>` and processing continues with exit code `0`. `EXIT` or `QUIT` prints a `BYE` line and stops; end-of-file also stops cleanly.

## Commands
- `INIT hp=1..200 ammo=0..300 armor=0..100 sector=0..9 wave=1..9` — initialize a fresh run. A second INIT is `ERR STATE`.
- `SPAWN id=<1..12 alnum> kind=grunt|brute|stalker hp=1..200 threat=1..20 sector=0..9` — register a unique enemy.
- `ENGAGE id=<id> weapon=pistol|rifle|smg|shotgun power=1..9` — spend ammo, apply integer damage, and trigger retaliation if the enemy survives.
- `SUPPLY kind=medkit|ammo|armor amount=1..50` — buy capped resources with score points.
- `ROLLBACK steps=1..10` — restore a checkpoint from the journal and truncate newer history.
- `REPORT mode=state|summary|filter ...` — inspect player state, aggregate statistics, or filtered/sorted enemies.
- `EXIT` — stop with a compact run summary.

## Fixed Arithmetic Rules
Weapons are `(ammo cost, damage multiplier, range)`: pistol `(1,2,3)`, rifle `(3,4,5)`, smg `(2,3,2)`, shotgun `(4,5,1)`. Damage is `power * multiplier`. Range is the absolute sector difference. Supply prices are medkit `12`, ammo `4`, armor `9` per unit. Resources cap at hp `200`, ammo `300`, armor `100`; overflow is rejected before charging score. Kill reward is `(20 + 2*max_hp + 3*threat + 4*power) * current_wave`, where `current_wave = min(20, initial_wave + kills // 4)`. Surviving enemies retaliate for `max(0, 2*threat - armor // 10)`, then armor loses one point when that raw pressure is positive. All arithmetic is integer-only; division is non-negative floor division.

## Report Forms
`REPORT mode=state` prints one `STATE` line. `REPORT mode=summary` prints one `SUMMARY` line with alive/down/total counts, integer mean, upper median, p90, and the highest-threat active enemy (id tie-break). `REPORT mode=filter key=kind|state|sector value=<v> [sort=id|hp|threat|sector] [order=asc|desc] [limit=1..50]` prints a `FILTER` header followed by `ENEMY` lines. Sorting uses id ascending as the stable tie-break; the default limit is 20.
