# Battle Royale Blitz — CLI Specification

Deterministic, tick-based battle royale arena simulator. Pure stdin -> stdout.
Blank lines are ignored. `QUIT` or EOF exits with code 0.

## Arena model
- Arena is a square grid of side `N` (2..64). Coordinates `x,y` are 0-based in `[0,N)`.
- Safe zone is an axis-aligned square `[zx, zx+zw) x [zy, zy+zw)` in grid cells.
- A player is at cell `(x,y)`, has `hp` (0..100), `kills`, `squad` (string, `-` = solo), `weapon` (loot tier 0..3).
- Damage per ATTACK = `8 + 3*tier`. Armor `vest` level 0..2 reduces damage by `2*vest`.
- Loot tiers: 0 = fists, 1 = pistol, 2 = rifle, 3 = sniper. Vests 0..2.

## Commands
### INIT n
Creates a fresh arena of side `n` with safe zone equal to the whole arena, no players, empty history.
Output `OK INIT <n>`. If arena already exists, output `OK INIT <n>` and reset everything.

### SPAWN id x y hp squad
Adds player `id` (token, no spaces) at `(x,y)` with `hp`, `kills=0`, `weapon=0`, `vest=0`.
- Errors: `ERR BAD_ARGS` (wrong arg count / non-integer), `ERR RANGE` (out of arena or hp outside 1..100),
  `ERR DUP_ID` (id already present), `ERR NO_INIT` (no arena).
- Output `OK SPAWN <id>`.

### LOOT id kind tier
Equips `kind` in {`weapon`,`vest`} at `tier`. Weapon tier 1..3 (0 allowed = fists), vest tier 0..2.
Only upgrades: if new tier <= current tier, output `OK LOOT <id> <cur>` without change (idempotent).
Output `OK LOOT <id> <tier>` when upgraded. Errors: `ERR NO_PLAYER`, `ERR BAD_ARGS`, `ERR RANGE`.

### MOVE id dx dy
Moves player by delta, clamped into arena bounds (clamp, never error on overflow).
If the player ends outside the safe zone, they take zone damage `5` per MOVE (hp floor 0).
`OK MOVE <id> <x> <y> <hp>`.

### ZONE shrink
Shrinks the safe zone: width becomes `max(2, w//2)` using non-negative floor division, keeping `zx,zy`
fixed. Applies zone damage `7` to every player outside the new zone. Dead players (hp 0) are removed
and recorded in history. Output `OK ZONE <w> <h> <alive>`.
`ERR NO_INIT` if no arena.

### ATTACK aid tid
Attacker `aid` attacks target `tid`. Requires same cell? No — requires Chebyshev distance <= 1.
Damage = `max(1, 8 + 3*attacker.weapon - 2*target.vest)`. If target hp reaches 0, target is removed,
attacker `kills += 1`. Output `OK ATTACK <aid> <tid> <dmg> <thp> <alive>`.
Errors: `ERR NO_PLAYER`, `ERR SELF`, `ERR_RANGE` is `ERR RANGE` (distance > 1), `ERR BAD_ARGS`.

### UNDO [k]
Rolls back the last `k` state-changing operations (default `k = 1`) (SPAWN, LOOT, MOVE, ZONE, ATTACK). `k` >= 0.
If `k` exceeds history depth, undo everything available and output `OK UNDO <actual>`.
Output `OK UNDO <k>` with actually applied count. `ERR BAD_ARGS`, `ERR NO_INIT`.

### RANK [k]
Lists the top `k` (default 10) alive players by: kills desc, hp desc, weapon tier desc, id asc.
Output one line per player: `RANK <pos> <id> <kills> <hp> <weapon> <squad>`, then `OK RANK <count>`.
`ERR BAD_ARGS`, `ERR NO_INIT`.

### STATE
Outputs `STATE <n> <zone_w> <zone_h> <alive> <total_kills> <history_depth>`.
`ERR NO_INIT`.

### STATS
Outputs aggregate snapshot lines and a final OK:
```
STATS alive <a>
STATS hp_total <t>
STATS hp_mean <floor mean>
STATS kills_total <k>
STATS squads <count of distinct squads among alive>
STATS best_weapon <tier or -1>
STATS in_zone <alive players inside the safe zone>
OK STATS <a>
```
`ERR NO_INIT`.

### Extra: SQUAD command
`SQUAD id name` reassigns squad label. Output `OK SQUAD <id> <name>`. Errors `ERR NO_PLAYER`, `ERR BAD_ARGS`.

## Errors
All errors print exactly one `ERR <CODE>` line and exit code stays 0. Unknown command -> `ERR UNKNOWN`.

## Determinism
Integer arithmetic only. No RNG, no clock, no file I/O beyond stdin.
