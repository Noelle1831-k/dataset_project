# Conquest Chronicles CLI Specification

Pure stdin -> stdout line protocol. Blank lines are ignored. Commands are case-insensitive
verbs; names and terrain words are ASCII tokens. EOF or `QUIT` exits with status 0.
All arithmetic is exact integer arithmetic. Scores are `power * 3 + loyalty * 2 + terrain_bonus`.

Terrains: `plains`, `hills`, `forest`, `coast`, `desert`, and `all` (query only).
Score bonuses: plains 100, hills 300, forest 250, coast 150, desert 50.
Defense bonuses: plains 2000, hills 4000, forest 3000, coast 1000, desert 0.
Attack bonuses: plains 1000, hills 400, forest 800, coast 600, desert 0.

## Commands

- `INIT <gold> <food>`: reset the empire and history; non-negative integers. Reply `OK INIT <gold> <food> 0`.
- `ADD <id> <name> <terrain> <power> <loyalty>`: create a territory (1..32 total).
  `id` 1..9999, name 1..16 alphanumeric/underscore, power 1..99999, loyalty 0..100.
  Reply `OK ADD <id> <score>`.
- `TRAIN <id> <gold> <food>`: spend resources. Power gains `gold/2 + food/3`; loyalty
  gains `(gold + food)/25` capped at 100; power capped at 99999. Spending 0/0 is invalid.
  Reply `OK TRAIN <id> <power> <loyalty>`.
- `ATTACK <attacker> <defender>`: integer battle.
  `atk = attacker.power*100 + attacker.loyalty*2 + attack_bonus + gold/10`;
  `def = defender.power*100 + defender.loyalty*2 + defense_bonus + food/10`.
  Higher score wins. Winner/loser updates are fixed and deterministic; ties make no change.
  Reply `OK ATTACK <winner> <atk> <def> <loser_power> <gold> <food>` (`winner=0` on tie).
- `RAZE <id>`: delete a territory. Reply `OK RAZE <id> <remaining_count>`.
- `UNDO <k>`: restore up to k recorded states. Reply `OK UNDO <actual> <remaining_history>`.
- `QUERY <terrain> <min_power>`: list territories with power >= min_power, sorted by id.
  Header `OK QUERY <count>`, then rows `T <id> <name> <terrain> <power> <loyalty> <score>`.
- `RANK <n>`: top n by score descending, ties by ascending id.
  Header `OK RANK <count>`, then rows `R <rank> <id> <score>`.
- `STATS`: `OK STATS <count> <total_power> <avg_power> <median_power> <max_power> <min_power> <avg_loyalty> <total_score>`.
- `QUIT`: exit 0.

## Error replies

All errors print exactly `ERR <CODE>` and keep the process alive with exit 0:
`COMMAND`, `SYNTAX`, `ARG`, `NAME`, `TERRAIN`, `EXISTS`, `NOTFOUND`, `RESOURCE`,
`STATE`, `CAPACITY`, `HISTORY`.
