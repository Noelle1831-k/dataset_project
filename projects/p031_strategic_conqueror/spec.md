# Strategic Conqueror — CLI Spec

All arithmetic is exact integer arithmetic. Gold is measured in integer coins.
Combat power is an integer computed from strength, terrain and unit type.
Every command prints exactly one status line (or one or more data lines).

## World model
A territory has: `id` (string, unique), `owner` (string), `terrain` in
`PLAIN|HILL|FOREST|MOUNTAIN|FORT`, `troops` (int >= 0), `gold` (int >= 0),
`power` (int >= 0, derived), `turn` (int, when last changed).

Terrain defence multiplier (percent, applied as integer floor division):
`PLAIN=100, HILL=130, FOREST=115, MOUNTAIN=160, FORT=200`.

Unit type multiplier for ATTACK (`INFANTRY`, `CAVALRY`, `ARCHER`):
`INFANTRY=100, CAVALRY=125, ARCHER=110`.

Terrain cost to move into (gold per soldier moved): `PLAIN=1, HILL=3,
FOREST=2, MOUNTAIN=5, FORT=2`.

## Commands (line protocol, whitespace separated tokens)

`INIT <territory:id> <owner> <terrain> <troops> <gold>` — create territory.
Duplicated id -> `ERR DUP_ID`. Unknown terrain -> `ERR TERRAIN`.
Negative numbers -> `ERR RANGE`. Success -> `OK INIT <id>`.
An `INIT` with no arguments resets the whole world and prints `OK RESET`.

`RECRUIT <id> <count>` — train `count` troops at 2 gold each from the
territory's own treasury. If `count <= 0` -> `ERR RANGE`. If territory
missing -> `ERR NO_ID`. If gold insufficient -> `ERR GOLD`. Success deducts
`2*count` gold, adds `count` troops, prints `OK RECRUIT <id> <troops>`.

`MOVE <src> <dst> <count>` — transfer troops (and nothing else) between two
territories owned by the SAME owner. Count must be > 0 and <= src troops.
Cost `count * cost(terrain(dst))` gold paid from src treasury.
Missing id -> `ERR NO_ID`. Owner mismatch -> `ERR_OWNER` prints `ERR OWNER`.
Not enough troops -> `ERR TROOPS`. Not enough gold -> `ERR GOLD`.
Success -> `OK MOVE <src> <dst> <srcTroops>`.

`ATTACK <src> <dst> <count> <unit>` — resolve a deterministic battle with
integer effective strength:
`attackEff = (count * unitMul(unit)) / 100` (floor),
`defendEff = (dst.troops * terrainMul(dst.terrain)) / 100` (floor).
If `attackEff > defendEff` the attacker wins: dst owner becomes src owner,
dst troops becomes `attackEff - defendEff`, src loses all `count` troops, and
plunder = `dst.gold / 2` moves from dst to src. Otherwise the defender holds:
attacker loses `count` troops and dst loses `min(dst.troops, attackEff / 2)`
troops (floor). Unknown unit -> `ERR UNIT`. Not enough troops -> `ERR TROOPS`.
Attacking own territory or same id -> `ERR OWNER`.
Success -> `OK ATTACK <result> <dst> <dstTroops>` where result is `WIN` or
`LOSS`.

`MOVE` to the same id -> `ERR SAME`. All numeric arguments must parse as
non-negative integers; malformed tokens -> `ERR RANGE`. Unknown command ->
`ERR CMD`, wrong arity -> `ERR ARGS`. `INIT` beyond 256 territories ->
`ERR CAPACITY`.

`UNDO` — revert the last mutating command (INIT/RECRUIT/MOVE/ATTACK).
Prints `OK UNDO <command>` or `ERR EMPTY` if the stack is empty.

`STATE <id>` — prints `STATE <id> <owner> <terrain> <troops> <gold> <power>`
where `power = troops * terrainMul(terrain) / 100`. Missing -> `ERR NO_ID`.

`QUERY <owner>` — prints `QUERY <owner> <count> <troops> <gold>` aggregating
over territories owned by that owner. Unknown owner -> `ERR NO_ID`.

`STATS` — prints `STATS <territories> <owners> <troops> <gold> <power>`
totals, then `TOP <n> <id> <power>` for up to 3 highest-power territories
sorted by power desc then id asc.

`QUIT` or EOF -> exit 0.
