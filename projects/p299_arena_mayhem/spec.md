# Arena Mayhem — Deterministic CLI Simulator

Turn-based arena shooter. Pure `stdin` -> `stdout`, EOF or `QUIT` exits 0, blank lines ignored.
All arithmetic is integer. Errors print exactly one `ERR <CODE>` line and the process keeps
running with exit code 0.

## State
Arena `W x H` (1..64 each), fighters (max 128). Each fighter: `id`, `x`, `y`, `hp` (cap 100),
`armor` (cap 50), `weapon`, `alive`, `kills`. Counters: `tick`, `moves`, `attacks`,
`pickups`, `damage`, `kills`.

Weapons: PISTOL r2/d10, RIFLE r3/d20, SHOTGUN r1/d35, SNIPER r6/d40. Distance is Manhattan.

## Commands
- `INIT <w> <h>` — reset world: arena size, tick 0, empty roster, cleared history.
- `ADD <id> <x> <y>` — new fighter, hp 100, armor 0, PISTOL. id = 1..8 chars,
  alnum/underscore, first char a letter, unique.
- `MOVE <id> <dx> <dy>` — dx,dy in -8..8; destination clamped into arena; tick+1, moves+1.
- `ATTACK <id> <target>` — same-cell allowed; target must be within weapon range.
  `raw = weapon.damage + attacker.kills * 2`; `absorbed = min(armor, raw / 3)`;
  `dealt = raw - absorbed`; `hp -= dealt` (floor 0), `armor -= absorbed`; tick+1,
  attacks+1, damage += dealt. On hp 0: target dead, attacker kills+1, `ELIM <target> <id>`.
- `PICKUP <id> <kind>` — kind in PISTOL/RIFLE/SHOTGUN/SNIPER/ARMOR/MEDKIT.
  ARMOR +25 (cap 50), MEDKIT +30 (cap 100), weapon kinds replace weapon. tick+1, pickups+1.
- `UNDO <n>` — n in 1..16, default 1; restore the snapshot taken before each of the last
  n state-changing commands. No partial undo: `ERR NO_UNDO` if fewer than n snapshots.
- `QUERY ...` — `FIGHTER <id>`, `CELL <x> <y>`, `ALIVE`, `RANGE <x> <y> <r>`,
  `WEAPON <name>`, `TOP <k>`.
- `STATE` — `OK STATE <tick> <fighters> <alive> <sum_hp> <sum_armor> <kills>`.
- `STATS` — `OK STATS <tick> <moves> <attacks> <pickups> <damage> <kills>
  <avg_hp> <median_hp> <top_weapon>` (avg/median over living fighters, integer floor,
  lower median at `(n-1)/2`; top weapon by count then lexicographic; `NONE` if no alive).
- `QUIT` — `OK BYE`, exit 0.

## Output shapes
```
OK INIT <w> <h>
OK ADD <id> <x> <y> <hp>
OK MOVE <id> <x> <y>
OK ATTACK <attacker> <target> <dealt> <target_hp>
ELIM <target> <attacker>
OK PICKUP <id> <kind> <hp> <armor> <weapon>
OK UNDO <n> <tick>
OK FIGHTER <id> <x> <y> <hp> <armor> <weapon> <alive:0|1> <kills>
OK CELL <x> <y> <count> [<id> ...]
OK ALIVE <n>
OK RANGE <count> [<id> <dist> ...]        (dist asc, then id asc)
OK WEAPON <name> <count> [<id> ...]       (id asc)
OK TOP <count> [<id> <kills> <hp> ...]    (kills desc, hp desc, id asc, living first)
OK STATE <tick> <fighters> <alive> <sum_hp> <sum_armor> <kills>
OK STATS ...
OK BYE
```
## Errors
`ERR CMD`, `ERR STATE`, `ERR SYNTAX`, `ERR ARG`, `ERR ID`, `ERR DUP`, `ERR RANGE`,
`ERR DEAD`, `ERR NO_UNDO`, `ERR FULL`.
