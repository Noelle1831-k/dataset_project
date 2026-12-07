# Battle Squad CLI Specification

## Protocol
Read UTF-8 lines from stdin until EOF or `QUIT`. Blank lines are ignored. Every command
prints zero or more newline-terminated result lines. Invalid commands never stop the
engine: they print an `ERR <CODE>` line and processing continues. Exit status is 0.

Tokens are separated by arbitrary whitespace. Command names are case-insensitive and
roles are case-sensitive (`TANK`, `DPS`, `SUPPORT`). Integers use decimal digits with an
optional sign; surrounding whitespace is handled by tokenization.

## State and limits
A roster holds at most 32 units. Each unit has an integer id in `1..9999`, a role,
power in `1..500`, armor in `0..300`, and hp in `20..2000`. Ids are unique.
At most 5 units may be deployed at one time. Score is
`3*power + 2*armor + hp/10 + role_bonus`, where role bonuses are TANK 10, DPS 25,
SUPPORT 20 and `/` is floor division on non-negative integers.

## Commands
- `INIT` clears the roster, deployment flags, and undo history. Output `OK INIT`.
- `RECRUIT <id> <role> <power> <armor> <hp>` adds a unit. Output
  `OK RECRUIT <id> <score>`. Errors: `ERR ARGS`, `ERR ROLE`, `ERR DUPLICATE`,
  `ERR CAPACITY`.
- `DISMISS <id>` removes a unit, deployed or not. Output `OK DISMISS <id>`.
  Errors: `ERR ARGS`, `ERR NO_UNIT`.
- `DEPLOY <id>` deploys an undeployed unit. Output `OK DEPLOY <id> <deployed_count>`.
  Errors: `ERR ARGS`, `ERR NO_UNIT`, `ERR ALREADY_DEPLOYED`, `ERR SQUAD_FULL`.
- `UNDO` reverts the most recent successful RECRUIT, DISMISS, or DEPLOY. Output
  `OK UNDO <KIND> <id>`; `ERR NO_HISTORY` when empty. INIT is not undoable.
- `BATTLE <enemy_power> <enemy_armor> <enemy_hp>` simulates deployed units.
  Enemy power is `1..9999`, armor `0..9999`, hp `1..99999`.
  Team attack is `sum(power) + DPS power bonus + 10 per SUPPORT`, defense is
  `sum(armor) + TANK armor bonus + 5 per deployed unit`, and health is
  `sum(hp) + TANK hp bonus`. Round damage is `max(1, attack - enemy_armor)`;
  the enemy hits for `max(1, enemy_power - defense)`. SUPPORT units heal 8 hp each
  after surviving an enemy hit, capped at starting health. Team attacks first.
  Output `BATTLE WIN <rounds> <hp_left>` or `BATTLE LOSE <rounds> <enemy_hp_left>`.
  Errors: `ERR ARGS`, `ERR BATTLE_RANGE`, `ERR NO_SQUAD`.
- `RANK <limit> [ROLE|ALL] [min_power]` ranks filtered roster units by score
  descending then id ascending. Limit is `0..32`. Min power is `0..500`.
  Output `RANK <count>` followed by `<position> <id> <role> <score>` rows.
  Errors: `ERR ARGS`, `ERR ROLE`.
- `STATS` prints `STATS <units> <deployed> <power_sum> <armor_sum> <hp_sum>
  <average_score> <median_score>`, using floor integer division for the average and
  the lower middle for an even-sized sorted score list. Empty state yields seven zeros.
- `QUIT` exits with status 0 and no output.

Unknown commands produce `ERR UNKNOWN`.
