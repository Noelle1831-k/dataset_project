# Party Formation Simulator

A deterministic line-protocol engine for building RPG heroes, assembling legal
parties, evaluating class synergy, and ranking formations. All statistics and scores
are integer values in the range 0..10000. Blank input lines are ignored.

## Commands

- `REGISTER id=<id> role=<TANK|DPS|HEALER|SUPPORT> power=<0..10000> synergy=<0..10000>`
- `FORM party=<id> members=<hero-id>,<hero-id>,...` (3 to 5 distinct registered heroes)
- `UPDATE id=<id> [power=<0..10000>] [synergy=<0..10000>]` (at least one stat)
- `REMOVE id=<id>` (also dissolves any party containing that hero)
- `EVAL party=<id>`
- `RANK top=<1..1000>` (score descending, formation step ascending, id ascending)
- `ROLLBACK step=<0..current>` (restore a recorded snapshot)
- `EXIT` or `QUIT` (also EOF) exits with status 0

## Score

For `n` members, `avg_power = sum(power) // n`, `avg_synergy = sum(synergy) // n`,
and `coverage` is the number of distinct roles. The score is
`avg_power * 6 // 10 + avg_synergy * 2 // 10 + coverage * 300 + n * 100`,
clamped to 10000. Ties rank by earlier formation step, then party id.

## Errors

Invalid input prints exactly `ERR <CODE>` and never terminates the process.
Codes include `SYNTAX`, `ARG`, `BOUNDS`, `BAD_ROLE`, `DUPLICATE`, `NOT_FOUND`,
`PARTY_SIZE`, `MEMBER_DUP`, and `UNKNOWN`.
