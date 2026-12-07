# Warlords Model-B CLI Contract

Deterministic line-oriented warlord strategy engine. Input is read from stdin and
answers are written to stdout. Blank lines are ignored; `EXIT` or `QUIT` terminates
with status 0. Invalid input always emits one `ERR CODE` line and keeps the process
alive. Entity IDs are canonical positive integers in `1..9999`, names are 1..12
characters from `[A-Za-z0-9_]`, and terrains are `PLAINS`, `FOREST`, `HILLS`,
`DESERT`, or `COAST`.

## Commands

`REGISTER <id> <name> <terrain> <gold> <troops>`
Creates an active level-1 warlord with territory 1. Gold is `0..99999` and initial
troops are `0..1000`. Duplicate IDs fail. Capacity is 64 warlords.

`RECRUIT <id> <units>`
Adds `units` in `1..1000` for 5 gold each. The resulting troop count may not exceed
`level * 1000`.

`UPGRADE <id>`
Raises level by one at a cost of `level * 200` gold. Levels are capped at 5.

`MARCH <attacker_id> <target_id> <troops>`
Sends `1..attacker troops` into battle. Attack score is
`troops * level * attack_terrain_mod`; defense score is
`target troops * target level * defense_terrain_mod`. Greater attack wins; ties
are repelled. A victor gains half the target's gold (floor division), absorbs its
territory, and ruins the target. A failed march loses all sent troops and inflicts
`(sent * attacker_level) / 4` defender casualties, capped by defender troops.

`ROLLBACK <steps>`
Replays the last `steps` successful mutations in reverse. Steps must be positive
and no greater than the journal depth. Failed commands are not journaled.

`FILTER <terrain> <min_power>`
Lists active warlords on the terrain whose power is at least `min_power`.

`LEADERBOARD <k>`
Lists up to `k` active warlords by descending power, then ascending ID. It also
prints the active count, integer mean power, integer median power and top power.

Power is `troops * level + gold / 2 + territory * 100`, with non-negative floor
division. All arithmetic is signed 64-bit integer arithmetic.

## Output

Successful mutations begin with `OK`. Filter rows use `ROW`, leaderboard rows use
`RANK`, and the leaderboard aggregate uses `SUMMARY`. All keys are lowercase and
space separated. Stable sorting is required for identical power values.

Terrain modifiers:
attack `PLAINS=120, FOREST=90, HILLS=100, DESERT=80, COAST=95`;
defense `PLAINS=100, FOREST=140, HILLS=130, DESERT=90, COAST=110`.
