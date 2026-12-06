# Warlords CLI Specification

The engine is a deterministic, turn-free province strategy simulation. It reads
commands from standard input one line at a time, writes results to standard
output, ignores blank lines, and exits with code 0 on `QUIT` or end of file.
Unknown commands and invalid arguments produce an `ERR <CODE>` line and never
terminate the process.

## World model

The world starts empty and can hold at most 256 provinces. A province has an
integer id (1..1000000), a one-token name, an owner token, one of the terrains
`plains`, `hills`, `forest`, `capital`, non-negative troop and gold integers.
Ids are unique. Names and owner tokens are 1..32 ASCII alphanumeric/underscore
characters. All numeric arithmetic is exact integer arithmetic.

Terrain troop capacity: plains 5000, hills 4000, forest 4500, capital 8000.
Terrain defense bonus: plains 20, forest 80, hills 120, capital 200.
Terrain attack bonus: plains 30, forest 10, hills 5, capital 40.
Recruit cost is 3 gold per soldier.

## Commands

- `INIT` clears every province and the undo history.
- `ADD <id> <name> <owner> <terrain> <troops> <gold>` creates a province.
  Output: `ADD <id>`.
- `BUILD <id> <troops>` recruits as many soldiers as possible, bounded by the
  requested amount, terrain capacity, and available gold. Each soldier costs
  3 gold. At least one soldier must be recruited.
  Output: `BUILD <id> <recruited> <cost> <troops> <gold>`.
- `RAID <source> <target> <troops>` sends troops from one province against a
  different owner's province. Attack power is `sent * 2 + attack_bonus(source)`.
  Defense is `target_troops + defense_bonus(target)`. On a win the attacker
  loses `defense / 3 + 1` soldiers, the target is captured with surviving
  troops, and all target gold is looted. On a loss all sent troops are lost and
  the defender loses `attack_power / 2` troops (not below zero).
  Output: `RAID <source> <target> <win|lose> <captured> <loot>`.
- `UNDO <k>` restores the world before the last `k` successful state changes.
  If fewer changes exist, no state is changed and `ERR NO_HISTORY` is emitted.
  Output: `UNDO <k>`.
- `QUERY <owner> [terrain]` lists matching provinces in ascending id order as
  `PROV <id> <name> <owner> <terrain> <troops> <gold> <score>`, then
  `COUNT <n>`. An unknown owner is an empty result, not an error.
- `RANK <k> [owner]` lists up to `k` highest-scoring matching provinces. Score
  is `troops * 10 + gold + terrain_score`, where terrain scores are plains 0,
  forest 25, hills 50, capital 100. Ties break by ascending id. Each ranking
  line is `RANK <position> <id> <score>`. A final analytics line is
  `STATS count=<n> troops=<sum> gold=<sum> mean=<floor mean troops> median=<floor median troops> max=<maximum troops>`.

## Error codes

`ERR CMD`, `ERR ARGS`, `ERR ID`, `ERR NAME`, `ERR OWNER`, `ERR TERRAIN`,
`ERR TROOPS`, `ERR GOLD`, `ERR DUP_ID`, `ERR CAPACITY`, `ERR ID_NOT_FOUND`,
`ERR NO_GOLD`, `ERR NO_CAPACITY`, `ERR SAME_OWNER`, `ERR NO_HISTORY`.
Every error exits 0 and processing continues.
