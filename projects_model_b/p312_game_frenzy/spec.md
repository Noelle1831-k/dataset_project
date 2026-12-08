# Game Frenzy — deterministic arena engine

The engine reads whitespace-separated `COMMAND key=value` records from stdin and
prints one or more canonical lines for every accepted command. Blank lines are
ignored. Invalid records print `ERR <CODE>` and never terminate the process.

## Domain

Three fighter roles have fixed integer bases:

| role | hp | atk | def |
| --- | ---: | ---: | ---: |
| STRIKER | 100 | 14 | 4 |
| GUARDIAN | 120 | 10 | 7 |
| RAVAGER | 90 | 16 | 3 |

Each fighter has one gear slot. Gear replaces the previous slot and recomputes
the maximum statistics from the role base:

| item | effect |
| --- | --- |
| BLADE | atk +6 |
| AEGIS | def +4 |
| CORE | max hp +20 |
| AMP | atk +2, def +2 |

Current hp is clamped when a maximum-hp bonus is removed.

## Commands

- `INIT` — clear fighters, tick and journal.
- `REGISTER id=<id> role=<ROLE>` — create a fresh fighter.
- `EQUIP id=<id> item=<ITEM>` — replace the fighter's gear.
- `STRIKE attacker=<id> target=<id>` — resolve one attack and advance one tick.
- `STEP n=<1..50>` — advance ticks and regenerate two hp per tick for living
  fighters, up to their maximum.
- `ROLLBACK n=<1..N>` — restore the state recorded before the last N mutations.
- `REPORT [id=<id>] [mode=summary|stats|filter|leaderboard] [filters...]`
  — emit an entity, aggregate statistics, a predicate-filtered table, or a
  ranked table. `EXIT` and `QUIT` end the stream with `BYE`.

## Strike arithmetic

Damage is `max(1, attacker.atk - target.def)`, plus two for a STRIKER attacker
and plus three while the attacker is at or below half health. A knockout
awards 100 bonus score and increments the knockout/wins counters; the target
records a loss. Every hit adds its damage to the attacker's score.

All statistics are non-negative integer arithmetic. Ties are resolved with
additional keys and finally by ascending fighter id, making output stable.
