# Realm Conquest -- Model-B Protocol

## Transport
The engine reads UTF-8 lines from stdin and writes one response line per
non-blank command. Tokens are separated by whitespace. Every argument is a
single `key=value` pair. EOF, `EXIT`, and `QUIT` terminate with status 0.
All arithmetic is non-negative integer arithmetic; every division is floor
division. Invalid requests never terminate the engine.

## Tokens
- names (`realm`, `army`, `target`): 1-16 characters, first character
  `a-z` or `0-9`, remaining characters `a-z`, `0-9`, `_`, or `-`.
- integers: ASCII digits only, value in `0..1000000`.
- terrain: `plain`, `forest`, `hills`, or `marsh`.
- status: `home` or `destroyed` (FILTER only).

## Commands
### INIT realm=<name> gold=<n> food=<n> troops=<n> terrain=<t>
Creates a realm capital and starting garrison. At most 8 realms. Initial
gold, food, and garrison may be zero. Duplicate name is an error.

### RECRUIT realm=<name> army=<id> troops=<n> terrain=<t>
Creates a home army owned by an active realm. `troops` is in `1..20000`;
cost is 2 gold and 1 food per soldier. A realm may own at most 8 armies.

### MARCH army=<id> target=<name>
Resolves one deterministic attack. Training and defender terrain determine
the attack/defence modifiers below. A realm cannot attack itself.

Training attack bonus (attacker terrain -> defender terrain):

| training | plain | forest | hills | marsh |
|----------|-------|--------|-------|-------|
| plain    |  10   |   -5   |   0   |  -10  |
| forest   | -10   |   10   |   5   |    0  |
| hills    |   0   |    5   |  10   |   -5  |
| marsh    |  -5   |    0   |  -5   |   10  |

Defence bonus: plain 0, forest 15, hills 25, marsh 5.
`attack = troops*(100+bonus)//100` and
`defence = garrison*(100+defence_bonus)//100`.

Victory when `attack > defence`: attacker losses are
`min(troops, garrison//3 + 1)`; the attacker loots one quarter of the
defender's gold and food; the defender becomes `conquered`, its garrison
becomes zero, and the attacker's conquest counter increments. Defeat:
attacker losses are `min(troops, max(1, troops//4))`, defender losses are
`min(garrison, attack*3//1000 + 1)`. An army with zero survivors becomes
`destroyed`.

### ROLLBACK step=<n>
Restores the complete state captured after revision `n` (`0` is the empty
initial state) and discards later revisions. The restored revision is not
incremented again.

### FILTER [army=<id>] [realm=<name>] [terrain=<t>] [status=<s>]
       [min_troops=<n>] [sort=<id|troops|terrain|realm>] [limit=<1..100>]
Defaults: sort `id` ascending, limit 10. `troops` sorts descending, all
other keys ascending; ties use army id ascending.

### REPORT [top=<1..8>]
Reports all realms, including conquered ones. Realm score is
`conquered*1000 + garrison*2 + gold//10 + food//20 + living army troops`.
Rows are ordered by score descending, gold descending, name ascending.
Statistics use floor mean, lower median, and the 90th percentile at sorted
index `9*n//10` capped to `n-1`; outliers are scores above `2*mean`.

## Responses
Successful commands start with `OK`; graceful failures start with `ERR`
followed by one stable code:
`UNKNOWN_CMD`, `BAD_ARGS`, `DUP_REALM`, `DUP_ARMY`, `NOT_FOUND`,
`RESOURCE`, `LIMIT`, `OWN_TARGET`, `CONQUERED`, `INACTIVE`, `DESTROYED`,
`STEP_RANGE`, `EMPTY`.
