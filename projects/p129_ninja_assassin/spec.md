# Mission specification - p129_ninja_assassin

Deterministic, turn based stealth assassination engine. Pure stdin -> stdout
line protocol, no wall clock, no randomness, no external state.

## Model

A one dimensional corridor of length `T` (tiles `0..T`). The ninja starts at
position `0` with an energy budget `E`, noise `0`, combo `0`, score `0`.

Each mark (`Target`) has: id (ASCII alnum/underscore, <= 8 chars), position
`pos` in `0..T`, priority `pri` in `1..5`, armor `armor` in `0..100`, and an
`alive` flag.

Worth of a live mark: `value = pri*100 + armor*2 + (T - pos)`.

## Commands

| Verb | Args | Effect |
|------|------|--------|
| `INIT` | `T E` | Reset mission and journal. `T` in 1..100000, `E` in 1..1000. |
| `SPAWN` | `id pos pri armor` | Insert a mark. Rejects duplicate ids. |
| `MOVE` | `steps` | Walk `|steps|` tiles; costs `|steps|` energy, adds `|steps|` noise, resets combo. |
| `SNEAK` | `steps` | Same walk but costs `2*|steps|` energy, keeps noise constant, increments combo. |
| `STRIKE` | `id` | Kill a live mark within reach 3, costing `1 + armor/10` energy; adds `pri` noise, increments combo, gains `value + combo*10`. |
| `UNDO` | - | Replay the newest journal frame (max depth 64). |
| `HISTORY` | - | Report journal depth and capacity. |
| `QUERY` | `targets\|reach\|dead\|pos\|tiles` | Filtered, corridor sorted listings. |
| `RANK` | `k` | Top `k` live marks by value desc, pos asc, id asc. |
| `BEST` | - | Highest worth live mark or `none`. |
| `STATS` | - | Aggregate integers: counts, score, floor mean value, lower median priority. |
| `STATE` | - | Scalar snapshot of the mission. |
| `QUIT` | - | Print `BYE`, exit 0. EOF also exits 0. |

## Errors

Every malformed or illegal command prints a single `ERR <CODE>` line and
leaves state untouched. Exit code stays 0. Codes: `ARGS`, `RANGE`, `NO_INIT`,
`DUP_ID`, `BOUNDS`, `NO_ENERGY`, `NO_TARGET`, `DEAD`, `OUT_OF_REACH`,
`BAD_QUERY`, `NO_UNDO`, `UNKNOWN`.

## Arithmetic rules

Only exact integers. All divisions are floor divisions on non-negative
numerators (`sum_value / alive_count`, `armor / 10`, `(count-1)/2`).
