# Arena Clash — deterministic tick battle CLI

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid input prints one `ERR <CODE>` line and the engine keeps running.

## State
- `mode`: `TDM` or `CTF` (unset before `INIT`)
- `tick`, `budget` (tick is always advanced by `TICK`)
- fighters (max 64): id, team, hp/maxhp, atk, armor, speed, zone (1..4), score, elims, guards
- `flag`: fighter id currently holding the flag in zone 4, or `-`
- captures per team, total damage dealt, undo stack (128 snapshots)

## Commands

### `INIT <mode> <budget>`
`mode` is `TDM` or `CTF`; `budget` is 1..10000. Resets all state.
`OK INIT <mode> <budget>`

### `ADD <id> <team> <hp> <atk> <armor> <speed>`
id 1..99999, team `RED`/`BLUE`, hp 1..9999, atk 0..999, armor 0..999, speed 1..999.
Starts in zone 1 with score 0, elims 0, guards 0. `OK ADD <id>`

### `ACT <id> STRIKE <target>`
damage = atk + speed // 4 - target.armor; min 1; halved (min 1) when the target
guards, consuming the guard stance. Attacker gains `damage` score, plus 100 and one
elim when the target drops to 0 hp. `HIT <id> <target> <damage> <target_hp>`

### `ACT <id> GUARD`
Sets the guard stance for one incoming strike; +5 score.
Errors with `ERR ACTION` when already guarding. `OK GUARD <id>`

### `ACT <id> MOVE <zone>`
zone 1..4. A real zone change grants +20 score. `MOVE <id> <zone>`

### `TICK [count]`
count defaults to 1 (1..1000). Rejected with `ERR BUDGET` when it would pass the
budget. Each tick: clear guard stances, advance tick, regenerate 1 hp every third
tick (capped at maxhp), then in CTF mode a lone alive occupant of zone 4 captures
(+50 score to every alive member of that team, +1 capture).
`TICK <tick> <alive_red> <alive_blue> <flag>`

### `UNDO`
Restores the snapshot taken before the most recent mutating command
(`INIT`/`ADD`/`ACT`/`TICK`). `OK UNDO <tick>` or `ERR NO_UNDO`

### `QUERY <team|ALL> <zone|ANY>`
Alive fighters only, id ascending. First `LIST <count>`, then one row each:
`F <id> <team> <hp> <maxhp> <atk> <armor> <speed> <zone> <score> <elims>`

### `RANK <k>`
All fighters with score > 0 ordered by score desc, elims desc, id asc. First
`RANK <n>`, then `R <pos> <id> <team> <score> <elims>`.

### `STATS`
`STATS <tick> <alive_red> <alive_blue> <red_caps> <blue_caps> <total_dmg> <red_score> <blue_score> <winner> <best_score>`
Winner is `RED`, `BLUE` or `DRAW` from summed team score; `best_score` is the
largest single-fighter score (0 when empty).

### `STATE`
`STATE <mode> <tick> <budget> <count> <flag>` (`-` for unset mode or no holder).

## Error codes
`ERR UNKNOWN_CMD`, `ERR ARGS`, `ERR RANGE`, `ERR MODE`, `ERR TEAM`, `ERR DUP_ID`,
`ERR CAPACITY`, `ERR NO_ID`, `ERR DEAD`, `ERR TARGET`, `ERR ACTION`, `ERR BUDGET`,
`ERR NO_UNDO`.

All arithmetic is integer-only, so every language produces byte-identical output.
