# Wild West Shootout — Model-B CLI Contract

## Runtime

The engine is a deterministic line protocol over stdin/stdout. Blank lines are ignored.
`EXIT` and `QUIT` stop the loop with exit code 0. Invalid input never crashes; it emits
`ERR <CODE>` and continues. Every number is an integer; accuracy is basis points
(0..10000). There is no clock, RNG, file I/O, or GUI.

## Commands

### REGISTER
`REGISTER id=<id> name=<name> role=<cowboy|outlaw|deputy|townsfolk> hp=<1..200> ammo=<0..50> acc=<0..10000> bounty=<0..1000000> [weapon=<revolver|shotgun|rifle>]`

Registers a unique combatant with zero kills and status `up`. The default weapon is
`revolver`. IDs are normalized to lowercase.

Output: `OK REGISTER <id> role=<role> score=<score>`

### ENGAGE
`ENGAGE id=<attacker> target=<target> weapon=<revolver|shotgun|rifle> shots=<1..6> distance=<near|mid|far>`

The attacker must be up and have enough ammunition. Each shot consumes one round.
A shot hits when its deterministic 32-bit checksum modulo 10000 is below the computed
hit chance. Damage is integer and clamps target HP at zero. A zero-HP target becomes
`down`; a kill increments the attacker's kill count and bounty by the target bounty.

Output: `OK ENGAGE <attacker>-><target> shots=<n> hits=<h> damage=<d> target_hp=<hp> status=<up|down>`

### UPDATE
`UPDATE id=<id> field=<hp|ammo|acc|bounty|weapon|role> value=<value>`

Changes one field within the domain bounds. A downed combatant cannot be updated.
Output: `OK UPDATE <id> <field>=<value>`

### REMOVE
`REMOVE id=<id>`

Removes an existing combatant permanently. Output: `OK REMOVE <id>`

### ROLLBACK
`ROLLBACK steps=<1..100>`

Restores the registry snapshot taken before the last `steps` successful mutations and
truncates the journal by that amount. Output: `OK ROLLBACK steps=<n> remaining=<journal-size>`

### FILTER
`FILTER [role=...] [weapon=...] [status=...] [min_hp=...] [max_hp=...] [sort=id|name|hp|bounty|score] [order=asc|desc] [limit=<1..50>]`

Filters live registry entries, applies inclusive HP bounds, sorts with an ID-ascending
final tie-break, and limits results. Output begins
`FILTER count=<n> up=<up> mean_hp=<mean> median_score=<median>`, followed by
`C <id> name=<name> role=<role> hp=<hp> ammo=<ammo> acc=<acc> bounty=<bounty> kills=<kills> status=<status> score=<score>`
for each row in order.

### LEADERBOARD
`LEADERBOARD metric=<hp|bounty|accuracy|kills|score> [limit=<1..50>]`

Ranks entries by the metric descending, then score descending, then ID ascending.
Output begins `LEADERBOARD metric=<metric> count=<n>`, followed by
`RANK <rank> id=<id> value=<metric-value> score=<score>`.

## Error Codes

`SYNTAX`, `ARG`, `DUP`, `RANGE`, `ROLE`, `WEAPON`, `NOT_FOUND`, `SELF`, `AMMO`,
`DOWN`, `HISTORY`, `LIMIT`, `METRIC`.
