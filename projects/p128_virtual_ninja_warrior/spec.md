# Virtual Ninja Warrior — CLI Engine Specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` prints `OK QUIT`
and exits 0; end of input exits 0 silently. Every malformed request prints one
`ERR <CODE>` line and keeps the engine alive with exit code 0.

## State

- `level` 1..9, `energy`/`max_energy` 1..9999, `stealth` 0..100
- `position` 0..`rooms`, where `rooms = 5 * level`
- `score` non-negative, `tick` counts applied ENGAGE/MOVE commands
- `defeated` count, `down` = 1 when energy reached 0
- enemies are 1-based records `{id, hp, max_hp, armor, threat, alive}`
- undo history holds up to 64 full snapshots; INIT clears it

Enemy generation for level `L`, index `i` (0-based):
`hp = 24 + ((i*17 + L*11) % 37)`, `armor = (i*5 + L*3) % 7`,
`threat = hp*2 + armor*3 + (i%3)*L`. Count is `4 + L`.

## Commands

### `INIT <level> <energy> <stealth>`
All three tokens must be integers. Level 1..9, energy 1..9999, stealth 0..100.
Resets score/tick/position/defeated/down/history and regenerates enemies.
Output: `OK INIT enemies=<n>`
Errors: `ERR ARGS` (count/non-integer), `ERR RANGE`.

### `ENGAGE <enemy_id> <weapon>`
Weapon is `KATANA` (14), `SHURIKEN` (8) or `STAFF` (11), case-sensitive.
`bonus = (stealth + level) // 8`, `net = max(1, base + bonus - armor)`.
If `net >= hp`: enemy dies, `score += threat + 5*level`, `energy -= 2`,
`stealth = min(100, stealth+2)`, `defeated += 1`, history push, tick += 1.
Output: `OK ENGAGE KILL <id> dmg=<net> score=<score>`
Otherwise: `hp -= net`, `energy -= (armor+1)*2`, `stealth = max(0, stealth-3)`,
history push, tick += 1. Energy is floored at 0 and sets `down`.
Output: `OK ENGAGE HIT <id> dmg=<net> hp=<hp>`
Errors: `ERR STATE`, `ERR ARGS`, `ERR NO_TARGET` (missing/dead id),
`ERR WEAPON`, `ERR DOWN`, `ERR ENERGY` (energy already 0 counts as down).

### `MOVE <steps>`
Steps 1..99. `cost = steps*2 + (steps*level)//5`; requires
`position + steps <= rooms` and `energy >= cost`.
Then `position += steps`, `energy -= cost`, `stealth = max(0, stealth-steps)`,
`score += steps*2`. Trap damage `level*3` applies when the new position is a
multiple of 7; energy floors at 0 and sets `down`. History push, tick += 1.
Output: `OK MOVE pos=<p> energy=<e> stealth=<s> trap=<t>`
Errors: `ERR STATE`, `ERR ARGS`, `ERR RANGE`, `ERR DOWN`, `ERR ENERGY`, `ERR BOUNDS`.

### `UNDO`
Restores the newest snapshot (including tick). Output: `OK UNDO tick=<t>`
Errors: `ERR STATE`, `ERR HISTORY` (empty stack).

### `QUERY <form>`
- `QUERY <id>`: `ENEMY <id> hp=<hp>/<maxhp> armor=<a> threat=<t> alive=<0|1>`
- `QUERY TOP <k>`: alive enemies by threat descending then id ascending, one
  `TOP <rank> <id> <threat>` line each, then `END TOP <count>`.
  `k` must be 1..alive count, else `ERR RANGE`.
- `QUERY RANGE <lo> <hi>`: alive enemies with `lo <= threat <= hi` by id
  ascending, `RANGE <id> <threat>` lines, then `END RANGE <count>`.
Errors: `ERR STATE`, `ERR ARGS`, `ERR RANGE`, `ERR NO_TARGET`, `ERR QUERY`.

### `STATS`
`STATS level=<l> alive=<a> defeated=<d> threat_total=<tt> avg_hp=<avg> max_threat=<mt> score=<sc> energy=<e> stealth=<s> pos=<p>`
`avg_hp` is integer floor over alive enemies (0 when none alive).

### `STATE`
`STATE level=<l> tick=<t> pos=<p>/<rooms> energy=<e>/<maxe> stealth=<s> score=<sc> alive=<a> defeated=<d> down=<0|1> history=<h>`

Unknown commands print `ERR CMD`. Commands other than INIT/QUIT before INIT print `ERR STATE`.
