# Realm Conquest CLI

A deterministic, stdin-to-stdout strategy simulation. Integers are used for all combat, economy and score calculations.

## State

Each realm has: numeric id, one-word name, terrain (`plain`, `forest`, `hill`), owner (`0` neutral, `1` player, `2` enemy), troops, gold and defense. The game also tracks a turn counter and a bounded undo stack. Successful mutations increment the turn.

## Commands

- `INIT <n>`: reset and generate `n` realms (`1..500`). Realm `i` gets id `i + 1`, name `R<i + 1>`, terrain cycling `plain/hill/forest`, owner cycling player/enemy/neutral, troops `10 + (i*7)%16`, gold `20 + (i*11)%30`, defense `3 + i%7`.
- `ADD <id> <name> <terrain> <owner> <troops> <gold> <defense>`: create a realm; rejects duplicates, bad terrain/owner, negatives or oversized values.
- `TRAIN <id> <units>`: spend `4` gold per unit on a player realm and add those troops.
- `MOVE <src> <dst> <units>`: move player troops. Same owner reinforcements add troops. Against another owner, attack power is `units*2`; defense power is `dst.troops + dst.defense*terrain_factor` where factors are plain=1, forest=2, hill=3. Strictly greater attack captures with `max(1,(attack-defense)/2)` survivors. Otherwise defenders lose `attack/2` troops.
- `UNDO`: restore the complete state before the most recent ADD/TRAIN/MOVE.
- `LIST [owner]`: print matching realms sorted by id, preceded by a count line.
- `RANK <k>`: print up to `k` player realms by score `troops*3 + gold*2 + defense*5`, descending score then ascending id.
- `STATS`: print counts by owner, aggregate totals, integer mean and lower median of troops, and the best realm score.
- `QUIT` or EOF: exit 0. Blank lines are ignored.

## Output and errors

Mutation acknowledgements begin with `OK`; listings begin with `LIST`/`RANK`/`STATS`. Any malformed input prints one `ERR <CODE>` line and processing continues with exit code 0. Codes include `ARG`, `UNINIT`, `ID`, `DUP`, `TERRAIN`, `OWNER`, `TROOPS`, `GOLD`, `UNDO_EMPTY`, `CMD`.
