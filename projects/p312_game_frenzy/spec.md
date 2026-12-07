# Game_Frenzy — deterministic arena combat CLI

Pure `stdin` -> `stdout`. One command per line, blank lines ignored, `QUIT` or EOF exits 0.
Every failure prints `ERR <CODE>` and keeps exit code 0.

## State
`World` holds fighters (id, hp, max_hp, atk, def, energy, score, kills, alive), global
unlock `points` (starts at 10), the set of unlocked weapons (starts `{blade}`) and an
undo stack of full snapshots.

## Weapons (mult basis points, energy cost, unlock cost)
| weapon | mult | energy | unlock |
|--------|------|--------|--------|
| blade  | 10000 | 10 | 0 |
| spear  | 12500 | 18 | 8 |
| axe    | 15000 | 25 | 12 |
| cannon | 20000 | 40 | 20 |

Damage = `atk * mult / 10000` floored, minus target `def`, clamped to at least 1.
Applied damage is capped by the target's current hp; the target never drops below 0.

## Commands
* `INIT <seed> <count>` — reset world, spawn player `p1` (hp 120 / atk 18 / def 4) and
  `count` enemies `e1..eN` using a seeded LCG (`s = (s * 1103 + 12345) % 1000003`).
  -> `OK INIT <count>`. codes: `ARGS RANGE`
* `ADD <id> <hp> <atk> <def>` -> `OK ADD <id>`. codes: `ARGS ID RANGE FULL`
* `ACT <attacker> <target> <weapon>` -> `OK ACT <dmg> <target_hp> <score_gain>`.
  codes: `ARGS ID DEAD SAME ENERGY WEAPON`
* `STEP <ticks>` — each tick regenerates +15 energy (cap 100) for every living fighter,
  then every living enemy attacks `p1` with `blade`. -> `OK STEP <ticks> <player_hp>`
* `UNDO <k>` -> `OK UNDO <applied>`. codes: `ARGS RANGE`
* `UNLOCK <weapon>` -> `OK UNLOCK <weapon> <points_left>`. codes: `ARGS WEAPON OWNED POINTS`
* `STATE <id>` -> `OK STATE <id> <hp> <maxhp> <atk> <def> <energy> <score> <kills> <alive|dead>`
* `QUERY ALL|ALIVE|DEAD|HP <lo> <hi>` -> `OK QUERY <n> <id...>` (ids ascending)
* `RANK <k>` -> `OK RANK <n> <id:score ...>` (score desc, then id asc)
* `STATS` -> `OK STATS <alive> <dead> <total_hp> <mean_hp> <median_hp> <top_score> <points> <weapons>`
* `QUIT` / EOF -> exit 0. Unknown verb -> `ERR CMD`.

All arithmetic is exact integer math (basis points, non-negative floor division), so the
four implementations agree byte for byte.
