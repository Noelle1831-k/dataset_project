# Battle Royale Blitz — Model-B CLI Specification

## Protocol
The engine reads one command per line from stdin. Blank lines are ignored. Every
successful result starts with `OK`; every rejected command prints `ERR <CODE>`
and the process keeps running with exit status 0. `EXIT` or `QUIT` (no arguments)
or EOF terminates with status 0. Coordinates, damage, health, and scores are
integers; there is no wall clock, randomness, or external state.

## Arena model
`INIT size=<50..1000> [zone=<1..size>]` resets the arena and journal. The storm
starts at `zone` (default `size`). `ZONE radius=<int> [damage=<1..50>]` shrinks
the safe circle; it must be strictly smaller than the previous radius. Alive
players outside the circle (squared distance from origin greater than radius
squared) lose true damage that armor cannot absorb.

## Players
`REGISTER id=<2..12 lowercase letters/digits/underscore> [hp=100] [armor=0]
[weapon=pistol|smg|rifle|sniper] [team=alpha|beta|solo] [x=0] [y=0] [kits=1]`
creates one player. IDs are unique. Coordinates must lie inside `[-size,size]`.
Health is `1..150`, armor `0..100`, kits `0..10`.

## Actions
`ACT id=<id> action=move dx=<int> dy=<int>` translates the player while keeping
coordinates inside the arena. `action=attack target=<id>` uses the current
Manhattan distance and the weapon envelope. Damage is mitigated by armor:
`absorbed = min(armor, damage*35/100)`, then armor wears by
`min(armor, damage/2)`. Attacks against a living teammate are forbidden,
except `solo` players are free-for-all. `action=heal` consumes one kit for 25
health (capped at 150). `action=retire` removes the player from the registry.
Successful actions advance the tick and are journaled.

## History and queries
`ROLLBACK [steps=1]` restores an earlier journal snapshot and truncates the
journal. `QUERY mode=id|filter|top|stats` supports:
- `id`: `QUERY mode=id id=<id>`
- `filter`: optional `team`, `weapon`, `status=alive|dead|all`, `minhp`,
  `maxhp`, `sort=id|score|hp`, `limit=1..100`
- `top`: `top=1..20`, `sort=score|kills|hp`, `status=alive|all`
- `stats`: aggregate mean, median, p90, extremes, outliers, kills, zone count.

Scores are integer: `kills*100 + hp*2 + armor*3 + kits*5 + (in_zone?40:0)`.
Multi-key sorting always ends with ascending player id. `avg_hp` is reported
with exactly two decimal places using integer hundredths.

## Error codes
`SYNTAX`, `ARG`, `STATE`, `DUP`, `NOTFOUND`, `DEAD`, `TEAM`, `RANGE`, `FULL`,
`EMPTY`, and `ZONE` are stable diagnostics. Invalid input never mutates state.
