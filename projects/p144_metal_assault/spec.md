# Metal Assault — Tactical Firefight Simulation CLI

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every malformed or illegal request prints a single `ERR <CODE>` line and the engine
keeps running with unchanged state.

## World model

* Squad of `n` soldiers (ids `1..n`): `hp=100`, `ammo=30`, `tier=1`, `score=0`,
  `shots=0`, `kills=0`.
* Enemy contacts (integer ids, unique): `hp`, `maxhp`, `threat`, `armor`, alive flag.
* Funds in whole credits.
* `AMMO_MAX = 30`, `MAX_TIER = 5`, reload price `3` credits per round,
  upgrade price `40 * tier` credits.

## Commands

### `INIT <soldiers> <funds>`
Rebuild the world. `soldiers` in `1..20`, `funds` in `0..100000`.
Output: `OK INIT soldiers=<n> funds=<f>`

### `SPAWN <eid> <hp> <threat> <armor>`
`eid` in `1..999` and unused; `hp` in `1..500`; `threat` in `1..100`; `armor` in `0..50`.
Output: `OK SPAWN enemy=<eid> hp=<hp> threat=<threat> armor=<armor>`

### `ENGAGE <sid> <eid> <shots>`
Fire `shots` rounds (1..30) at a living enemy. Per round the soldier spends one
round of ammo and deals `tier * 10 - armor`, clamped to a minimum of `1`; applied
damage is capped by the enemy's remaining hp. Each applied point adds one score
point. When the enemy drops to 0 hp it dies and the soldier gains
`threat * 10` score and one kill, and firing stops immediately.
Output: `OK ENGAGE soldier=<sid> enemy=<eid> shots=<used> damage=<total> enemy_hp=<hp> <KILLED|ACTIVE> ammo=<ammo> score=<score>`

### `RELOAD <sid> <rounds>`
Buy `rounds` (1..30) rounds at 3 credits each. Ammo may not exceed 30.
Output: `OK RELOAD soldier=<sid> ammo=<ammo> funds=<funds>`

### `UPGRADE <sid>`
Raise weapon tier by one for `40 * tier` credits; tier cap is 5.
Output: `OK UPGRADE soldier=<sid> tier=<tier> funds=<funds>`

### `UNDO`
Restore the snapshot taken before the last successful mutation.
Output: `OK UNDO restored=<remaining-history-depth>`

### `QUERY SOLDIER <sid>`
`SOLDIER id=<id> hp=<hp> ammo=<ammo> tier=<tier> score=<score> shots=<shots> kills=<kills>`

### `QUERY ENEMY <eid>`
`ENEMY id=<id> hp=<hp> max=<maxhp> threat=<threat> armor=<armor> status=<ALIVE|DEAD>`

### `QUERY LIST`
`LIST count=<alive>` followed by one `CONTACT id=<id> hp=<hp> threat=<threat> armor=<armor>`
line per living contact, sorted by threat descending then id ascending.

### `QUERY RANK <k>`
Soldiers sorted by score descending then id ascending; at most `k` rows.
`RANK n=<rows>` followed by `POS <pos> id=<sid> score=<score> kills=<kills>`.

### `QUERY STATE`
`STATE soldiers=<n> alive_enemies=<ae> total_enemies=<te> funds=<f> kills=<tk> score=<ts>`

### `STATS`
`STATS soldiers=<n> enemies_alive=<ae> enemies_total=<te> kills=<tk> score_total=<ts>
score_mean=<floor mean> score_median=<upper median> score_max=<mx> funds=<f> ammo_total=<at>`

## Error codes

`ERR ARGS`, `ERR RANGE`, `ERR NO_INIT`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR DEAD`,
`ERR AMMO`, `ERR AMMO_CAP`, `ERR FUNDS`, `ERR MAX_TIER`, `ERR UNDO_EMPTY`,
`ERR UNKNOWN_CMD`.
