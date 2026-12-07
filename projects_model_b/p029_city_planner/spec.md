# City Planner (Model B)

A deterministic, tick-based city planning CLI. Input is whitespace-separated
`COMMAND key=value` records on stdin; output is canonical plain text. Blank
lines are ignored and `EXIT` or `QUIT` ends the stream with status 0.

## State

The city starts only after `INIT`. State contains the current tick, treasury,
population, happiness, and an indexed set of buildings. Every building has a
case-sensitive identifier, a kind (`res`, `com`, or `ind`), a lower-case
district, and a level from 1 through 5.

| kind | build cost | upgrade cost | tax/tick | upkeep/tick | housing | jobs |
|------|------------|--------------|----------|-------------|---------|------|
| res  | 100        | 50 * level   | 7 * level| 3 * level   | 25 * lvl| 0 |
| com  | 160        | 80 * level   | 11 * lvl | 5 * level   | 0       | 14 * lvl |
| ind  | 220        | 110 * level  | 16 * lvl | 7 * level   | 0       | 18 * lvl |

Demolition refunds `build_cost * level / 4` using non-negative integer floor
division. At most 256 buildings may exist.

## Commands

- `INIT [budget=N]` resets all state, treasury to N (default 1000), tick 0,
  population 0, happiness 50, and clears the journal.
- `BUILD id=... kind=... district=...` checks identifier, kind, district,
  uniqueness, capacity, and funds before taking a snapshot.
- `UPGRADE id=...` raises a building one level for `upgrade_cost`; level 5 is
  the hard limit.
- `DEMOLISH id=...` removes a building and credits its refund.
- `STEP [n=N]` advances 1..20 ticks. Each tick credits tax, pays upkeep, moves
  population toward `min(housing, jobs + 5)` by `ceil(abs(delta)/8)`, and
  moves happiness toward its target by at most 4.
- `ROLLBACK [n=N]` restores the last 1..10 successful mutation snapshots;
  if fewer snapshots exist the command fails atomically with `ERR EMPTY`.
- `QUERY` is the reporting/search command.
  - `mode=summary` (default) prints aggregate and statistical lines.
  - `mode=list` accepts `kind`, `district`, `sort` (`id`, `level`, `tax`,
    `capacity`, `jobs`, `district`), `order=asc|desc`, and `limit=1..50`.
  - `mode=rank` groups by district and accepts `sort` (`score`, `capacity`,
    `jobs`, `tax`), `order`, and `limit`. Score is
    `tax*4 + capacity + jobs*2 - upkeep*3`; ties use district ascending.

Identifier and district values are 1..16 ASCII letters/digits/underscore/hyphen.
Integer literals allow an optional minus sign and at most 12 digits. Every
invalid command emits exactly `ERR CODE` and leaves state unchanged, except for
successful mutations.

## Errors

`SYNTAX`, `COMMAND`, `RANGE`, `STATE`, `KIND`, `EXISTS`, `NOT_FOUND`, `FUNDS`,
`LIMIT`, `EMPTY`, `MODE`, `SORT`.

All parse and domain errors return process status 0. Unknown commands and bad
fields never terminate the stream.
