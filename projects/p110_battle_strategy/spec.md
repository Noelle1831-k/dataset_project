# Battle Strategy — CLI Specification

Deterministic stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic; no floating point is ever printed.

## Commands

| Command | Reply |
|---|---|
| `INIT <sectors> <supply>` | `OK INIT <sectors> <supply>` |
| `DEPLOY <id> <name> <power> <sector> <cost>` | `OK DEPLOY <id> <name>` |
| `MOVE <id> <sector>` | `OK MOVE <id> <sector>` |
| `ACT <id> <target>` | `OK ACT <id> <target> <WIN\|DRAW\|LOSE>` |
| `UNDO` | `OK UNDO <actions_left>` |
| `STATE` | header `STATE <sectors> <supply_left> <active> <defeated> <total>` then `U <id> <name> <power> <sector> <status>` per unit, id ascending |
| `QUERY sector <s>` | `QUERY sector <s> <n>` then `Q <id> <name> <power>` (active only; power desc, id asc) |
| `QUERY name <prefix>` | `QUERY name <prefix> <n>` then `Q <id> <name> <power>` (id asc) |
| `QUERY status <ACTIVE\|DEFEATED>` | `QUERY status <state> <n>` then `Q <id> <name> <power>` (id asc) |
| `RANK <k>` | `RANK <n>` then `R <pos> <id> <name> <power>` (active only; power desc, sector asc, id asc) |
| `STATS` | `STATS units=<n> active=<a> defeated=<d> power_total=<p> power_mean=<m> power_median=<md> supply_used=<u> supply_left=<l> sectors_used=<su> top_sector=<ts>` |

## Ranges and validation

* `sectors` 1..64, `supply` 0..100000, `power` 1..1000, `cost` 0..supply_left, `id` 1..1000000.
* `name` is 1..31 chars from `[A-Za-z0-9_-]`, unique per id.
* A sector must be 1..sectors. A unit may only `ACT` on a target in the same sector.
* Query `prefix` matches names by case-sensitive prefix; empty prefix matches everything.

## Combat rules (integer only)

Combat is resolved from the power difference `diff = attacker.power - target.power`:

```
WIN  : diff > 2   -> target DEFEATED, attacker.power -= max(1, target.power // 5)
DRAW : -2 <= diff <= 2 -> both powers -= 5 (floored at 1)
LOSE : diff < -2  -> attacker.power -= 15 (floored at 1)
```

## Statistics

* `power_mean = power_total // units` (0 when there are no units).
* `power_median` is the middle power after ascending sort, or `(a + b) // 2` for an even count.
* `sectors_used` counts distinct occupied sectors (any status); `top_sector` is the most populated sector, smallest sector wins ties, 0 when empty.

## Error replies

`ERR ARGS`, `ERR STATE`, `ERR SECTOR`, `ERR SUPPLY`, `ERR ID`, `ERR DUP`, `ERR NAME`, `ERR POWER`, `ERR COST`, `ERR STATUS`, `ERR SAME`, `ERR RANGE`, `ERR TARGET`, `ERR QUERY`, `ERR UNDO_EMPTY`, `ERR UNKNOWN`.
History keeps at most 64 snapshots; older snapshots are discarded first.
