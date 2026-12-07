# Role Playing Battle Simulator

Deterministic stdin/stdout engine. Commands are case-sensitive; arguments are tokens.
Blank lines are ignored. EOF or a bare `QUIT` exits with status 0.

## State
A roster holds at most 64 characters. An id is 1..16 characters from `[A-Za-z0-9_]`
and must be unique. A team is `A` or `B`. Character fields are integers:
hp 1..5000, atk/def/spd 0..1000. A character is alive when hp > 0.
`power = hp*2 + atk*3 + def*2 + spd*4`.

## Mutation commands
- `ADD <id> <team> <hp> <atk> <def> <spd>` -> `OK ADD <id>`
- `UPDATE <id> <field> <value>` -> `OK UPDATE <id> <field> <value>`
  Fields are `hp`, `atk`, `def`, `spd`, `team`; value follows the ranges above.
- `DELETE <id>` -> `OK DELETE <id>`
- `UNDO` -> `OK UNDO <last_action>`; restores the roster before the latest
  ADD/UPDATE/DELETE/STEP. At most 128 snapshots are retained.
- `STEP` -> `OK STEP <turn> <hits> <ko>`. Each round requires a living member
  on both teams. Living actors act in speed-descending, id-ascending order.
  An actor targets the living opponent with highest speed, then lowest hp,
  then lowest id. Damage is `atk - def//2`, minimum 1. Resolution is sequential.
  Actors killed before their turn do not act. The turn counter increments once.

## Read commands
- `QUERY <team> <status>` -> `OK QUERY <n>` then one line per match,
  sorted by id: `<id> <team> <hp> <atk> <def> <spd>`.
  team is `A|B|ALL`; status is `ALIVE|DEAD|ALL`.
- `RANK <k>` -> `OK RANK <n>` then `<rank> <id> <power>` for up to k alive
  characters, ordered by power desc, hp desc, id asc.
- `STATS <team>` -> `OK STATS <count> <alive> <total_hp> <avg_hp> <avg_power> <best_id>`
  where team is `A|B|ALL`, division is integer floor, and best_id is the
  alive character with greatest power (ties by id asc), or `-` when none.
- `QUIT` -> exits; extra arguments produce `ERR ARG_COUNT` instead.

## Errors
Invalid input prints exactly one line `ERR <CODE>` and processing continues.
Codes: CMD, ARG_COUNT, ID, TEAM, VALUE, DUP_ID, FULL, NOT_FOUND, FIELD,
LIMIT, STATUS, EMPTY_HISTORY, BATTLE.
