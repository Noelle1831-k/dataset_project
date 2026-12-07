# Shadow Strike — Model B CLI Contract

Pure stdin to stdout. One command per line, whitespace-separated `key=value`
arguments. Blank lines are ignored. `EXIT` or `QUIT` exits with status 0.
All semantic errors print `ERR <CODE>` and keep the process alive.

## State
An INIT creates a mission and clears the registry and journal. Mission status is
`active`, `completed`, or `failed`. Targets may be `active` or `eliminated`.

## Commands
- `INIT mission=<id> security=<1..1000> alert_limit=<1..1000> turn_limit=<1..200>`
- `DEPLOY agent=<id> stealth=<0..1000> skill=<0..1000>`
- `DEPLOY target=<id> guard=<0..1000> value=<1..1000>`
- `STRIKE agent=<id> target=<id>` (target must be active)
- `FILTER kind=agents|targets [status=all|active|eliminated] [sort=id|score|skill|stealth|strikes|guard|value] [limit=1..50]`
- `REPORT section=state|leaderboard|metrics [limit=1..50]`
- `ROLLBACK [steps=1..64]`

## Strike arithmetic (all integer)
- attack = skill * 3 + stealth + 100
- defense = guard * 2 + mission.security
- success when attack >= defense; silent when attack >= defense + 250
- silent exposure = max(0, 80 - stealth // 20); loud exposure = 180; miss = 300
- success points = target.value * 100 + (silent ? 300 : 100)
- turn increments on every strike. Status becomes failed when alert exceeds
  alert_limit or turn exceeds turn_limit; otherwise completed when no active
  targets remain.

## Error codes
`SYNTAX`, `RANGE`, `ARG`, `STATE`, `NOT_FOUND`, `DUPLICATE`, `LIMIT`, `EMPTY`,
`UNKNOWN_COMMAND`. Every error exit code is 0.
