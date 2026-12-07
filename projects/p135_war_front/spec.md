# War Front — Deterministic Front Simulation Engine

Turn/tick-based strategy CLI. Pure stdin -> stdout, `QUIT` or EOF exits 0, blank lines ignored.

## World model
`INIT` resets the war front to 5 sectors (ids 1..5) with fixed enemy garrisons
`[40, 60, 80, 100, 120]`, zero own troops, zero reserve, turn 0.
Sectors have `enemy` and `own` integer strengths. Status is derived:
- `HELD` when own > 0 and enemy == 0
- `CONTESTED` when own > 0 and enemy > 0
- `ENEMY` when own == 0 and enemy > 0
- `EMPTY` when both are 0

## Commands (all output on stdout, exit code always 0)
| Command | Success output |
|---|---|
| `INIT <gold> <supply> <turn_limit>` | `OK INIT <gold> <supply> <turn_limit>` |
| `RECRUIT <n>` | `OK RECRUIT <n> <reserve> <gold> <supply>` |
| `DEPLOY <sid> <troops>` | `OK DEPLOY <sid> <troops> <own> <reserve>` |
| `STEP` | `OK STEP <turn> <controlled> <reserve> <gold> <supply> <total_own>` |
| `UNDO` | `OK UNDO <remaining_history> <turn>` |
| `STATE` | `STATE ...` plus 5 `SECTOR <id> <enemy> <own> <status>` lines |
| `QUERY SECTOR <sid>` | `SECTOR <id> <enemy> <own> <status> <power> <threat>` |
| `QUERY TOP <k>` | `RANK <pos> <id> <power> <status>` lines then `END RANK <count>` |
| `STATS` | `STATS ...` then `STATS2 ...` |

`STATE` header: `STATE <turn> <limit> <gold> <supply> <reserve> <controlled>`.

`STATS` line: `STATS <total_own> <total_enemy> <controlled> <reserve> <avg_enemy> <median_enemy> <score>`.
`STATS2` line: `STATS2 <max_own> <min_enemy> <held_ratio_bp>` where `held_ratio_bp = controlled * 2000`.

## Numeric rules (exact integers, non-negative division)
- INIT domains: gold `0..1000000`, supply `0..1000000`, turn_limit `1..1000`.
- RECRUIT: n `1..10000`; cost gold `n*5`, supply `n*2`; check gold first.
- DEPLOY: sid `1..5`; troops `1..10000`; troops must not exceed reserve.
- power = `own*2 - enemy` (signed). threat = `enemy - own*2` (signed).
- Top ranking: power descending, then sector id ascending; k clamped to `1..5`.
- median_enemy = sorted enemy values index 2; avg_enemy = `total_enemy // 5`.
- score = `controlled*100 + total_own*2 + reserve - total_enemy`.

## STEP resolution (single tick)
1. If `turn >= turn_limit` -> `ERR NO_TURNS`.
2. `turn += 1`.
3. For each sector in ascending id:
   - own == 0 and enemy > 0: `enemy = min(999, enemy + 4)` (reinforcement).
   - own > 0 and enemy > 0: `loss_own = (enemy + 3)//4`,
     `loss_enemy = (own*2 + 2)//3`; subtract clamped amounts from both sides.
4. Upkeep `need = (total_own + 9)//10`. If supply >= need, subtract.
   Otherwise set supply 0 and every deployed sector loses 1 troop (desertion).
5. Income `gold += controlled_count * 15` (cap 1000000).

## Undo
Every successful RECRUIT, DEPLOY and STEP pushes a full pre-action snapshot
(gold, supply, turn, reserve, sectors) onto a history stack capped at 200.
`UNDO` restores the newest snapshot. Empty stack -> `ERR NO_UNDO`.

## Error codes (precedence: init state, arg count, parse, domain, resource)
`ERR ARGS`, `ERR RANGE`, `ERR SECTOR`, `ERR RESERVE`, `ERR GOLD`, `ERR SUPPLY`,
`ERR NO_TURNS`, `ERR NO_UNDO`, `ERR STATE`, `ERR UNKNOWN`.
Commands other than INIT/QUIT require an initialized world (`ERR STATE`).
