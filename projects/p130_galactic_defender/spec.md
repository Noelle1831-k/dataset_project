# Galactic Defender - deterministic CLI simulation

The galaxy is a ring of `N` numbered planetary systems (`1..N`). A commander
initializes the sector, deploys defender ships, moves them along the ring, and
engages hostile ships. Every successful mutation is snapshotted so that it can
be rolled back. All arithmetic is integer arithmetic and all input is line based.

## Commands

- `INIT <planets>`: reset all state; `1 <= planets <= 16`. Capacity is `planets * 8`.
- `DEPLOY <id> <planet> <attack> <hull> <fuel>`: create a living ship. IDs are
  unique positive integers, attack/hull are `1..999`, fuel is `0..999`.
- `MOVE <id> <planet>`: travel clockwise or counter-clockwise along the ring.
  With `d = min(|a-b|, N-|a-b|)`, the fuel cost is `2*d + 1`.
- `ENGAGE <attacker> <target>`: both ships must be alive, distinct, and at the
  same planet. Damage is `max(1, attack + 2*kills - planet_value//2)`. A target
  whose hull reaches zero is destroyed and the attacker gains one kill.
- `UNDO <steps>`: restore the state from `steps` mutations ago. History holds
  the most recent 64 snapshots.
- `QUERY SHIP <id>`: print `SHIP id planet attack hull fuel kills alive`.
- `QUERY PLANET <id>`: print `PLANET id value count [ship_ids...]` with living
  ship IDs sorted ascending.
- `QUERY TOP <k>`: print `RANK count`, then ranked living ships by kills desc,
  attack desc, hull desc, id asc. Each line is
  `RANK index id score kills attack hull planet`; score is
  `kills*1000 + attack*10 + hull`.
- `QUERY STATS`: print totals over living ships, integer mean, lower median,
  and the planet with the largest summed attack (smallest ID on ties).
- `QUIT`: print `BYE` and exit zero. EOF also exits zero.

Blank lines are ignored. Every invalid command prints one `ERR <CODE>` line and
processing continues with exit code zero. Codes include `STATE`, `BAD_ARG`,
`BAD_SYNTAX`, `PLANET`, `DUP_SHIP`, `CAPACITY`, `UNKNOWN_SHIP`, `DEAD`,
`SAME_PLANET`, `SELF`, `FUEL`, and `NO_HISTORY`.

Planet value is deterministic: `((p*p + 3*p + 7) % 11) + 1` for a planet
number `p`. It contributes half its value, floored, as local defense.
