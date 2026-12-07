# Gunner Strike — CLI Simulation Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All state is integer. Any invalid command prints `ERR <CODE>` and keeps the simulation alive.

## Commands

| Command | Meaning |
| --- | --- |
| `INIT <hp> <ammo>` | Reset run: hp 1..1000, ammo 0..500, tick/score/x/kills/combo zeroed, enemy roster and history cleared. |
| `SPAWN <id> <hp> <armor> <reward>` | Register enemy; id 1..12 alnum chars, hp 1..9999, armor 0..999, reward 0..9999, roster cap 12. |
| `FIRE <id> <weapon>` | Consume ammo, damage enemy by `max(1, base + power*9 - armor)`; kill pays `reward + combo*5`. Survivors retaliate `3 + maxhp/10 + armor/4 - armor_rank*3` (never below 0). |
| `MOVE <dx>` | Shift x by signed dx, `1 <= abs(dx) <= 50`, resulting x in [-500, 500]. |
| `UPGRADE <power\|armor\|ammo>` | Pay score, rank up to 3; armor adds +20 maxhp, ammo adds +20 rounds. |
| `UNDO` | Restore the previous snapshot (history depth 20). |
| `STATE` | `STATE tick=.. hp=../.. ammo=.. score=.. x=.. kills=.. combo=.. best=.. power=.. armor=.. ammo_up=..` |
| `RANK <all\|alive\|dead\|top k>` | Deterministic ordering: alive first, reward desc, hp desc, id asc. |
| `STATS` | Aggregates: roster totals, alive count, hp sum, dead reward sum, floor mean hp. |

## Weapons

`pistol` cost 1 base 18, `smg` cost 3 base 34, `cannon` cost 6 base 70.

## Error codes

`ERR ARG`, `ERR CMD`, `ERR NOINIT`, `ERR DEAD`, `ERR RANGE`, `ERR BOUNDS`, `ERR ID`,
`ERR DUP`, `ERR CAP`, `ERR WEAPON`, `ERR NOENT`, `ERR DEADTARGET`, `ERR AMMO`,
`ERR ABILITY`, `ERR MAX`, `ERR FUNDS`, `ERR MODE`, `ERR EMPTY`.
