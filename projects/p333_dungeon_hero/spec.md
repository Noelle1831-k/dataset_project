# Dungeon Hero CLI Specification

Deterministic stdin/stdout simulation of a hero clearing a dungeon. Every command
is one line; blank lines are ignored; `QUIT` or EOF exits with status 0. Invalid
input prints `ERR <CODE>` and never crashes.

## State

Hero: `maxhp hp atk def gold keys potions alive room`. Starts at `entrance`.
Rooms are records with `id depth ehp emax eatk gold key hidden cleared links`.
Links are undirected and stored sorted. History holds up to 128 snapshots taken
before each successful state mutation.

## Commands

- `INIT <maxhp> <atk> <def> <potions>` resets the whole run.
- `ROOM ADD <id> <depth> <ehp> <eatk> <gold> <key> <hidden>`
- `ROOM SET <id> <field> <value>` fields: depth, ehp, eatk, gold, key, hidden
- `ROOM DEL <id>` removes the room and every link pointing at it.
- `ROOM LINK <from> <to>` adds a bidirectional link.
- `MOVE <id>` moves the hero; from `entrance` only depth-1 rooms are reachable,
  otherwise the target must be linked. Hidden rooms consume one key.
- `FIGHT` resolves combat in the current room (hero strikes first).
- `UNDO [k]` restores up to `k` snapshots (default 1, clamped to available).
- `QUERY [STATE|ALL|STATS|TOP <k>|<id>]` prints state, listings or room records.
- `STATS` prints dungeon aggregates.

## Scores and stats

`score = gold*3 + depth*2 + key*5 - ehp`. Ranking sorts by score descending then
id ascending. `meddepth` is the lower median of room depths. All arithmetic is
integer-only.

## Error codes

`NO_INIT BAD_CMD BAD_ARG BAD_FIELD ROOM_EXISTS ROOM_NOT_FOUND HERO_PRESENT
SELF_LINK LINK_EXISTS NO_LINK LOCKED NO_ENEMY NOT_IN_ROOM HERO_DEAD NO_UNDO
CAPACITY`
