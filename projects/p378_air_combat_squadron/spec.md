# Air Combat Squadron — CLI Spec

Pure `stdin -> stdout` line protocol. Blank lines are ignored. `QUIT` or EOF exits `0`.
All arithmetic is exact integer arithmetic; divisions are floor divisions on non-negative
values only. Errors print one line `ERR <CODE>` and the process keeps running.

## State

Squadron: `name`, `credits`, `fuel`, `turn`, `active`, roster of planes.
Plane: `id`, `class` (interceptor|bomber|stealth), `atk`, `def`, `speed`, `cost`,
`missions`, `kills`, `damage`.

`power = atk * 3 + def * 2 + speed`.

## Commands

| Command | Arguments | Output |
| --- | --- | --- |
| `INIT` | `<name> <credits> <fuel>` | `OK INIT <name> <credits> <fuel>` |
| `ADD` | `<id> <class> <atk> <def> <speed> <cost>` | `OK ADD <id> <credits_left>` |
| `UPGRADE` | `<id> <atk\|def\|speed> <amount>` | `OK UPGRADE <id> <field> <value> <credits_left>` |
| `MISSION` | `<id> <enemy_hp> <enemy_atk> <enemy_def>` | `OK MISSION <id> <WIN\|LOSE> <rounds> <dmg> <reward>` |
| `UNDO` | — | `OK UNDO <planes> <credits>` |
| `RANK` | `[k]` (default 3, 1..50) | `OK RANK <n>` then `<id> <power>` lines |
| `QUERY` | `<field> <op> <value>` | `OK QUERY <n>` then `<id>` lines |
| `STATS` | — | `OK STATS <n> <total> <mean> <median> <max> <min> <kills> <damage> <outliers>` |
| `STATE` | — | `OK STATE <name> <credits> <fuel> <turn> <planes> <total_power>` |
| `QUIT` | — | (no output, exit 0) |

### Ranges
`credits 0..1000000`, `fuel 0..1000000`, `atk/def/speed 0..200`, `cost 1..100000`, `amount 1..20`,
`enemy_hp 1..1000`, `enemy_atk 0..100`, `enemy_def 0..100`, `QUERY value -100000..100000`.
Every stat upgrade is capped at `200` (inclusive); exceeding it is `ERR LIMIT`.

### Costs
`ADD` debits `cost`. `UPGRADE` debits `amount * 12`. `MISSION` debits `fuel_cost = 12 + enemy_hp // 10`.

### Dogfight model (deterministic)
`plane_hp = 100 + def`, `enemy_hp` as given. Up to `24` rounds; each round:
`enemy_hp -= max(1, atk * 2 - enemy_def)`, then if enemy still alive
`plane_hp -= max(1, enemy_atk - def // 2)`. Attacker resolves first, so a mutual
killing blow is a `WIN`. `reward = 50 + enemy_hp_initial // 2` on a win, else `0`.
The plane's `damage` accumulates `100 + def - plane_hp` (never negative), `missions`
increments on every accepted mission, `kills` increments on a win.

### Ordering
`RANK`: `power` descending, then `speed` descending, then `id` ascending (lexicographic).
`QUERY`: matching planes listed by `id` ascending. Output value lines follow the `OK`
header line, one plane id per line.

### Undo
Every successful `ADD`, `UPGRADE` and `MISSION` pushes a full snapshot first.
`UNDO` restores the most recent snapshot (history is capped at 32 entries).
`turn` increments on each accepted mutation and is restored by `UNDO`.

## Error codes
`ERR NO_INIT`, `ERR ARG`, `ERR DUP_ID`, `ERR CREDITS`, `ERR NO_ID`, `ERR FUEL`,
`ERR LIMIT`, `ERR NO_UNDO`, `ERR CMD`.
