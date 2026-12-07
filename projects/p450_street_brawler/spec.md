# p450_street_brawler — Street Brawler CLI Engine

Deterministic stdin->stdout turn-based brawler simulation. Blank lines are ignored.
`QUIT` or EOF terminates with exit code 0. Invalid input prints `ERR <CODE>` and continues.

## State
World: level (1..5), max_hp (50..200), energy (0..120), score, damage, hits, defeated.
Entity(opponent): id (1..16 lowercase alnum/underscore), name (1..16 lowercase alnum/underscore),
hp (1..500), atk (1..80), tier (1..3), guard (0..40), alive flag, slot index (0..47).

## Commands
- `INIT <level> <max_hp> <energy>` — reset world + journal. -> `OK <level> <max_hp> <energy>`
- `SPAWN <id> <name> <hp> <atk> <tier>` — create opponent (unique id, max 48 slots).
  -> `OK <id> <hp>`  (duplicate -> ERR DUPLICATE, full -> ERR STATE)
- `STRIKE <id> <combo>` — combo 1..8. base = 4 + 3*combo + 2*level - 2*tier (min 1);
  if guard>0: damage = base//2 and guard = max(0, guard - 2*combo), else damage = base.
  hp -= damage (floor 0), hits += 1, energy = min(120, energy + 3).
  On defeat: alive=0, defeated += 1, score += 50 + 3*atk + 20*tier + 10*level + 5*combo.
  -> `HIT <id> <damage> <hp_after> <defeated:0|1>`
- `GUARD <id> <shield>` — shield 0..40, alive only. -> `OK <id> <guard>`
- `SPECIAL <id> <kind>` — kind flurry|heavy|sweep, energy cost 20|30|15.
  flurry: dmg = 3*(3+level), ignores guard.
  heavy:  raw = 20 + 4*level - 2*tier; halved if guard>0.
  sweep:  if guard>0 -> dmg = 6 + 2*level + 2*guard, then guard = 0; else dmg = 6 + 2*level.
  Apply damage (floor 0), defeat reward same formula with combo term 0, hits += 1.
  -> `SP <kind> <id> <damage> <hp_after> <energy> <defeated:0|1>`
- `UNDO <n>` — roll back up to n mutations (1..64) in reverse order.
  -> `UNDO <applied> <score>`  (empty journal -> ERR NOUNDO)
- `QUERY <mode> [arg]` — modes: `all`, `alive`, `tier <1..3>`, `hp <min>`, `name <prefix>`.
  Sorted by id ascending. -> `Q <count>` then `E <id> <name> <hp> <atk> <tier> <guard> <alive>`
- `RANK <k>` — top-k (1..48) alive by threat desc, id asc; threat = hp + 3*atk + 15*tier + 2*guard.
  -> `RANK <count>` then `R <pos> <id> <threat>`
- `STATS` — -> `STATS <alive> <defeated> <total_hp> <avg_hp> <max_threat_id> <damage> <hits> <energy> <score>`
  avg_hp = total_hp // alive (0 when none); max_threat_id = "none" when none.

## Error codes
SYNTAX (token count/unknown command), ARG (non-integer/bad name), RANGE (out of bounds),
NOTFOUND (unknown id), DUPLICATE, STATE (not initialized / slot capacity), NOUNDO.
