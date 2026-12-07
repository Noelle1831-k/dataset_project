# Sharpshooter Defense — CLI Simulation Spec (v2.0)

Grid base defense. The base sits at `(0,0)`. Enemy waves spawn deterministically
on the grid border and march one tile per tick toward the base (x first, then y).
Snipers occupy tiles, fire once per tick at the nearest in-range enemy, and earn
credits with every kill. Losing enemies damage the base.

All arithmetic is integer. Accuracy is expressed in basis points (`0..10000`).
Input is a line protocol on stdin; blank lines are ignored; `EOF` or `QUIT`
terminates with exit code 0. Invalid input prints `ERR <CODE>` and continues.

## Rifles

| rifle | power | range | accuracy (bps) | cost |
|-------|-------|-------|----------------|------|
| MK1   | 2     | 6     | 7500           | 40   |
| MK2   | 3     | 9     | 8000           | 90   |
| M24   | 5     | 12    | 8500           | 160  |

## Commands

### `INIT <w> <h> <base_hp> <credits>`
`1 <= w,h <= 40`, `1 <= base_hp <= 100000`, `0 <= credits <= 1000000`.
Resets the whole state (units, enemies, tick, totals, history).

### `DEPLOY <unit_id> <x> <y> <rifle>`
Requires init, unique id (1..16 chars), in-bounds tile, no other unit on the
tile, rifle in table, credits >= cost, at most 8 units. Deducts cost.

### `UPGRADE <unit_id>`
Requires init and an existing unit. Cost `50 + 40 * level`; power `+1`,
level `+1`; max level 5. Deducts credits.

### `RETIRE <unit_id>`
Removes an existing unit, freeing its tile. Credits are not refunded.
Prints `OK RETIRE <id> UNITS=<n> CREDITS=<c>`.

### `STEP <n>`
`1 <= n <= 50`, requires init and base alive. Per tick:
1. `tick += 1`, spawn one enemy (id increments, hp `1 + spawn_index/10` capped 6).
2. Every unit fires at the nearest enemy (Manhattan distance, tie: lower enemy id)
   within `range`; hit iff `(tick*37 + seed*101 + enemy*13 + shots*7) % 10000 < acc`.
3. Surviving enemies move one tile toward the base; enemies entering `(0,0)`
   leak, dealing their remaining hp to the base.

### `QUERY <BASE|ENEMIES|TICK|ARSENAL|unit_id>`
`BASE` -> `BASE HP=<hp> MAX=<max> CREDITS=<c> TICK=<t>`
`ENEMIES` -> `ENEMIES <n>` then `ENEMY <id> HP=<hp> POS=<x>,<y>` per enemy (ascending id)
`TICK` -> `TICK <t>`
`ARSENAL` -> `ARSENAL 3` then `RIFLE <name> POWER=.. RANGE=.. ACC=.. COST=..` per rifle
unit id -> `UNIT <id> RIFLE=<r> POWER=<p> LEVEL=<l> KILLS=<k> SHOTS=<s> HITS=<h> ACC=<bps> POS=<x>,<y>`

### `TOP <k>`
`1 <= k <= unit_count`. Prints `TOP <k>` then `RANK <i> <id> KILLS=<k> ACC=<bps> POWER=<p>`
ordered by kills desc, accuracy desc, id asc.

### `STATS`
`STATS UNITS=<n> SHOTS=<s> HITS=<h> KILLS=<k> LEAKS=<l> ACC=<bps> CREDITS=<c> BASE=<hp> TICK=<t> AVG=<mean kills> MEDIAN=<median kills>`
Integer mean (floor) and lower-median over per-unit kills; `0` when no units.

### `UNDO`
Pops the most recent snapshot (taken before every `INIT/DEPLOY/UPGRADE/STEP`),
prints `ROLLBACK DEPTH=<remaining> TICK=<t>`. History depth cap 32; empty -> `ERR NO_HISTORY`.

### `QUIT`
Prints `BYE TICK=<t>` when initialized, else `BYE`, and exits.

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR UNKNOWN_CMD`, `ERR NO_INIT`, `ERR DUP_ID`,
`ERR NO_UNIT`, `ERR RIFLE`, `ERR BOUNDS`, `ERR OCCUPIED`, `ERR CAPACITY`,
`ERR CREDITS`, `ERR MAX_LEVEL`, `ERR BASE_DESTROYED`, `ERR NO_HISTORY`.

## Determinism
No clock, no RNG, no file I/O. Enemy spawn placement and hit rolls are closed-form
integer formulas of tick, unit seed, enemy id and shot count.
