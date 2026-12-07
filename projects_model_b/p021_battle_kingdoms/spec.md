# Battle Kingdoms — CLI engine spec (Model-B cohort)

Deterministic, integer-only, stdin -> stdout line protocol. Every command replies with
exactly one logical block of `key=value` tokens (or `ERR <CODE>`). All arithmetic is
non-negative integer floor division; no floats, no clocks, no randomness.

## Entities

A kingdom is created by `INIT` and owns three resources (`gold wood stone`, cap 999999),
four building counters (`farms mines barracks walls`, cap 200 each), three unit counters
(`spear archer knight`, cap 5000 each), two raid counters and a `status`
(`ACTIVE` / `FALLEN`). Names are ASCII alphanumeric/underscore, 1..16 chars, start with a
letter, and are canonicalised to lowercase.

```
power        = 10*farms + 15*mines + 20*barracks + 25*walls
             + 12*spear + 18*archer + 30*knight
             + gold//100 + wood//100 + stone//100
attack_base  = 12*spear + 18*archer + 30*knight + 20*barracks
defense_base = 10*spear + 24*archer + 34*knight + 25*walls + 15*barracks
troops       = spear + archer + knight
```

## Commands

| Command | Arity | Reply |
| --- | --- | --- |
| `INIT <name> <gold> <wood> <stone>` | 4 | `OK INIT <name> tick=<t>` |
| `BUILD <name> <FARM\|MINE\|BARRACKS\|WALL> <count>` | 3 | `OK BUILD <name> <KIND> <count> tick=<t>` |
| `RECRUIT <name> <SPEAR\|ARCHER\|KNIGHT> <count>` | 3 | `OK RECRUIT <name> <UNIT> <count> tick=<t>` |
| `RAID <attacker> <defender> <PLAIN\|FOREST\|HILL\|FORTRESS>` | 3 | `OK RAID ...` |
| `ROLLBACK <steps>` | 1 | `OK ROLLBACK reverted=<n> tick=<t>` |
| `INSPECT <name>` / `INSPECT ALL` | 1 | `STATE ...` / `STATE` lines + `END INSPECT count=<n>` |
| `REPORT SUMMARY` | 1 | `SUMMARY ...` |
| `REPORT LEADERBOARD <k>` | 2 | `RANK ...` lines + `END LEADERBOARD count=<n>` |
| `REPORT FILTER <KEY> <LT\|LE\|EQ\|GE\|GT> <value>` | 3 | `ROW ...` lines + `END FILTER ...` |
| `EXIT` / `QUIT` | 0 | terminates with exit code 0 |

`count` is 1..50 for buildings and 1..500 for units. Costs per unit:

```
FARM 50/30/0   MINE 80/50/20   BARRACKS 120/80/40   WALL 100/40/90
SPEAR 20/10/0  ARCHER 35/25/0  KNIGHT 60/20/15
```

Insufficient resources answer `ERR GOLD`, `ERR WOOD` or `ERR STONE` (checked in that
order); a capacity overflow answers `ERR LIMIT` before any spending happens.

## Raid resolution

```
terrain       atk_bp  def_bp
PLAIN         11000    9000
FOREST         9000   11000
HILL           8500   12000
FORTRESS       7500   13000

atk_str = attack_base  * atk_bp // 10000
def_str = defense_base * def_bp // 10000
closeness    = min(atk_str,def_str) * 10000 // max(atk_str,def_str)   (10000 if equal, 0 if both zero)
winner_loss  = 1000 + closeness * 2000 // 10000
loser_loss   = 2500 + closeness * 3000 // 10000
```

The attacker wins only when `atk_str > def_str`; ties favour the defender. Both sides lose
troops at their loss rate (per-type floor), the winner loots `3000/10000` of every
defender resource (capped by the 999999 storage limit), and afterwards any kingdom with
`troops == 0 and walls == 0` becomes `FALLEN`. A kingdom with no attacking units answers
`ERR NO_TROOPS`; fallen or unknown kingdoms answer `ERR FALLEN` / `ERR NOT_FOUND`.

## Journal

Every successful `INIT`, `BUILD`, `RECRUIT` and `RAID` snapshots the full registry plus
the pre-command tick. `ROLLBACK n` restores the snapshot taken before the n-th most recent
entry, truncates the log and rewinds the tick. `ROLLBACK` beyond the log answers
`ERR JOURNAL`. All invalid input answers `ERR <CODE>` on stdout with exit code 0.
