# Battle Squad CLI Protocol

Battle Squad is a deterministic turn-based squad manager. The engine reads one
command per line from standard input and writes canonical result lines to
standard output. Blank lines are ignored. `EXIT` and `QUIT` terminate with
status 0. Every accepted or rejected command also exits 0.

## Grammar

Commands are uppercase-insensitive; fields are lowercase `key=value` tokens
separated by whitespace. Duplicate fields and unknown fields are rejected.
Identifiers and names contain `A-Z a-z 0-9 _ -` with length 1..16 (id) or
1..24 (name). Role is one of `vanguard`, `ranger`, `medic`.

## Commands

`RECRUIT id=u1 name=Alpha role=vanguard power=80 stamina=100 cost=5`
requires all six fields. Id must be unique. Power/stamina are 0..999; cost is
1..99. Successful result: `OK RECRUIT <id> units=<n>`.

`UPDATE id=u1 [power=N] [stamina=N] [cost=N]` changes one or more mutable
stats. At least one stat field is required. Names and roles are immutable.
Result: `OK UPDATE <id> power=<n> stamina=<n> cost=<n>`.

`REMOVE id=u1` removes the unit. Result: `OK REMOVE <id> units=<n>`.

`DRILL [wave=N]` simulates the active squad against one deterministic wave
(1..20, default 1). Role-adjusted power is exact integer arithmetic:

- vanguard: `power * 11 // 10`
- ranger: `power * 12 // 10`
- medic: `power * 9 // 10`

Team attack is the sum plus `7 * active + wave * 3`; team defense is stamina
sum plus `5 * active`. Enemy attack is `50 + wave * 17`; enemy defense is
`70 + wave * 12`. A win requires `attack + defense//2 >= enemy_attack +
enemy_defense//2`. Winning score is `500 + margin*3 + active*10`; losing score
is `max(0, 200 + margin*2)`. Result:
`OK DRILL result=WIN loss wave=<n> score=<n> attack=<n> defense=<n>
enemy=<n> wins=<n> losses=<n>`.

`ROLLBACK [steps=N]` restores the full registry and battle statistics N states
back (N 1..16, default 1). History has at most 96 frames and drops the oldest
on overflow. Result:
`OK ROLLBACK steps=<n> units=<n> wins=<n> losses=<n>`.

`ROSTER [role=...] [active=0|1] [min_power=N] [max_power=N]
[sort=id|power|stamina|cost] [order=asc|desc] [limit=N]` returns
`ROSTER count=<n> total_power=<sum>` followed by one
`UNIT id=... name=... role=... power=... stamina=... cost=... active=0|1`
line per selected unit. Ties always break by ascending id. `limit` is 1..100,
default 100.

`STATS` prints one `STATS units=...` summary line and one
`POWER mean=... median=... p90=... min=... max=... outliers=...` line.
Percentile p90 uses sorted index `((n-1)*90)//100`; median uses the lower
middle for even counts. `winrate_bp = wins*10000//(wins+losses)`; outlier
means power above mean by more than 100.

## Errors

Rejections print one `ERR <CODE>` line and leave state untouched. Codes are
`SYNTAX`, `UNKNOWN`, `MISSING`, `VALUE`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`,
`FULL`, `HISTORY`, and `LIMIT`.
