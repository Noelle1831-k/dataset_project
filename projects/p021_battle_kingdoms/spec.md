# Battle Kingdoms — CLI Engine Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `EOF` or `QUIT`
terminates with exit code 0. Every invalid input prints one `ERR <CODE>` line
and keeps the engine running (exit code stays 0).

## State
A kingdom holds: `id`, `name`, `terrain`, `gold`, `food`, `wood`, `army`,
`farms`, `mines`, `mills`, `barracks`, `alive`. The engine also tracks a turn
counter `tick` and an append-only battle log.

Terrains and their basis-point modifiers `(farm,mine,lumber,defense,attack)`:
PLAIN 10000/10000/10000/10000/10000, FOREST 8000/6000/15000/12000/9000,
HILL 7000/13000/8000/14000/10000, SWAMP 6000/5000/7000/9000/7000,
MOUNTAIN 5000/16000/6000/16000/8000.

## Commands
- `ADD <id> <name> <terrain> <gold> <food> <wood> <army>` — register a kingdom.
  Duplicate id -> `ERR DUP`; non-integer/negative/overflow -> `ERR ARG`;
  unknown terrain -> `ERR ARG`.
- `BUILD <id> <FARM|MINE|MILL|BARRACKS> <count>` — pay costs, add buildings.
  Costs per unit: FARM (gold 10, wood 20), MINE (gold 15, wood 30),
  MILL (gold 20, wood 10), BARRACKS (gold 30, wood 40). count >= 1.
- `TRAIN <id> <INF|ARCH|CAV> <units>` — pay per-unit costs and add troop
  strength. INF cost 3/2/1 (gold/food/wood) strength 1; ARCH 4/2/3 strength 2;
  CAV 6/4/2 strength 3.
- `BATTLE <attacker> <defender> <units>` — send troop strength `units` to war.
  Requires `units >= 1` and `army >= units`. Attack power =
  `units * atk_mod // 10000`. Defense power = `(army * def_mod // 10000) + barracks * 8 + mills * 2`.
  If attack power > defense power the attacker wins: defender loses 30% army,
  attacker loses 30% of the sent strength, attacker loots 20% of each defender
  resource. Otherwise the defender wins: attacker loses all sent strength and
  the defender loses 15% army. A defender reduced to 0 army is conquered
  (`alive = NO`) and the attacker gains 100 score-relevant prestige.
  Each battle is appended to the log.
- `TICK <n>` — advance `n` turns (1..99). Per turn each living kingdom earns
  `(mines*5+2)*mine_mod//10000` gold, `(farms*6+3)*farm_mod//10000` food,
  `(mills*4+2)*lumber_mod//10000` wood; then pays `army//3` food upkeep.
  If food is short the kingdom starves: food becomes 0 and army drops by 10%.
- `UNDO` — restore the state captured before the last mutating command
  (ADD/BUILD/TRAIN/BATTLE/TICK). `ERR EMPTY` when nothing can be undone.
- `STATE [id]` — with an id print one detail line, without an id print every
  kingdom id in lexicographic order.
- `RANK <k>` — top `k` living kingdoms by score (desc), army (desc), id (asc).
- `STATS` — aggregate economy/production/battle report.

## Score
`score = gold//10 + food//10 + wood//10 + army + (farms+mines+mills+barracks)*5
+ prestige` where `prestige` starts at 0 and grows by 100 per conquest
(`alive` kingdoms only are ranked, but score is stored for all).
