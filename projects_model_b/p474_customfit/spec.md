# CustomFit — Model-B line protocol

CustomFit stores a fitness profile per user and generates a deterministic seven-day
workout schedule from a fixed exercise catalog. All arithmetic is integer-only.

## Protocol
One command per line, `key=value` tokens, case-insensitive command words. Blank lines
are ignored. `EXIT`, `QUIT`, or EOF terminate with status 0. Malformed commands print
`ERR <CODE>` and leave state unchanged; the process continues.

## Commands
- `REGISTER user=<id> level=<1..5> goal=<strength|endurance|weight_loss|mobility> days=<2..7> minutes=<20..120> equipment=<bodyweight|basic|gym> [adherence=<0..100>]`
- `UPDATE user=<id> FIELD=value ...` — one or more of level, goal, days, minutes, equipment, adherence.
- `REMOVE user=<id>`
- `GENERATE user=<id>` — creates `Pnnnn`, a plan with one routine per training day, plus rest days.
- `FILTER [level=] [goal=] [days=] [equipment=] [min_adherence=] [sort=id|adherence|load|weekly] [order=asc|desc] [limit=<1..20>]`
- `LEADERBOARD metric=<adherence|load|weekly> top=<1..20>`
- `REPORT user=<id>`
- `ROLLBACK steps=<1..20>` — restores the registry before the last N mutations.

## Plan construction
Eligible exercises require `exercise.min_level <= level` and
`exercise.equipment <= user's equipment rank`. Goal pools are fixed. For training day
`d` and slot `j`, the pool index is advanced from `(seed + 3*d + 5*j) % pool_size`
until an unused catalog entry is found. `seed` is the sum of user-id character codes
modulo 16. Session count is `2 + (minutes>=60) + (level>=4)`, capped at four.
A session load is the sum of exercise loads plus `minutes/10`. A plan's state is ACTIVE
when its revision equals the user's revision, otherwise STALE.

## Output
Numeric values are decimal integers. Lists print a `OK ... <count>` header then one
record per line. Ranking is descending by metric, then ascending by user id.
