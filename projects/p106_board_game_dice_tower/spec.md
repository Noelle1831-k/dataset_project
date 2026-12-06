# Board Game Dice Tower — Deterministic CLI Specification

A virtual dice tower for board games. Dice are dropped into a tower of deflector
pegs; the deterministic seeded stream decides the face and the peg drift. No
wall clock, no OS randomness, integer arithmetic only.

## State

- `sides` (2..100, default 6), `dice` per drop (1..20, default 2),
  `levels` of pegs (0..10, default 3), `seed` (1..1000000000).
- `rng` — Lehmer stream: `state = (state * 48271) % 2147483647`.
- `rolls` — append-only list of `{id, faces, total}`, at most 400.
- `history` — snapshots for undo, at most 48 entries.

## Roll algorithm (per die)

1. `raw = next_rng()`; base face `= (raw % sides) + 1`.
2. For each peg level: `step = next_rng()`, `kind = step % 3`.
   `kind == 0` -> drift `+1`, `kind == 1` -> drift `-1`, else no change.
   If `|drift| > 2` the die hits a wall: stop descending (`break`).
3. `face = clamp(base + drift, 1, sides)`.

## Commands

| Command | Form | Output |
| --- | --- | --- |
| INIT | `INIT <sides> <dice> <levels> <seed>` | `OK INIT <sides> <dice> <levels>` |
| CONFIG | `CONFIG <sides> <dice> <levels>` | `OK CONFIG <sides> <dice> <levels>` |
| DROP | `DROP [count]` | `ROLL <id> <f1,f2,...> TOTAL <t>` |
| UNDO | `UNDO` | `OK UNDO <KIND> <ref>` |
| QUERY | `QUERY <id>` | `ROLL <id> <faces> TOTAL <t>` |
| LIST | `LIST <min_total>` | `ROW <id> <total> <dice>` per match, then `END <n>` |
| RANK | `RANK <k>` | `RANK <pos> <id> <total>` then `END <n>` |
| STATS | `STATS` | summary line + `DIST ...` line |
| STATE | `STATE` | `STATE sides=.. dice=.. levels=.. seed=.. rolls=.. next=.. hist=..` |
| QUIT | `QUIT` | none, exit 0 |

`DROP` without count uses the configured dice-per-drop (1..20). `RANK` sorts by
total descending, then id ascending; `k` is clamped to the roll count.

Errors print `ERR <CODE>` and never abort: `BAD_ARGS`, `BAD_RANGE`, `NO_ROLL`,
`HISTORY_EMPTY`, `UNKNOWN_CMD`, `NOT_INIT`, `FULL`.

Statistics use non-negative integer arithmetic: mean is floor of
`total_dice_value / dice_count`, median is the lower median of sorted roll
totals (empty -> 0).
