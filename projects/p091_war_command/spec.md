# War Command — deterministic stdin protocol

One command per line. Blank lines are ignored. `EOF` or `QUIT` terminates with exit code 0.

## Commands

| Command | Arguments | Effect |
|---|---|---|
| `INIT` | `<gold> <supply_cap>` | Reset the empire: gold, supply ceiling, home territory and five enemy territories. |
| `RECRUIT` | `<id> <TYPE> <count>` | Create a unit (`INF`, `ARC`, `CAV`) in `HOME`; spends gold and supply. |
| `DEPLOY` | `<id> <territory>` | Move a unit to an owned territory (idempotent when already there). |
| `ATTACK` | `<id> <territory>` | Resolve one deterministic battle against an enemy territory. |
| `DISBAND` | `<id>` | Delete a unit and refund a quarter of its recruitment cost. |
| `UNDO` | — | Restore the state before the most recent mutating command. |
| `RANK` | `<k> [territory]` | Top-k forces by power (descending), ties by ascending id. |
| `STATS` | — | Aggregate report: units, gold, supply, territory count, power, median. |
| `QUIT` | — | Terminate the session. |

## Rules

* Unit stats: `INF` cost 10 / attack 3 / supply 1, `ARC` 15 / 4 / 1, `CAV` 25 / 6 / 2.
* Enemy defense: `NORTH` 24, `SOUTH` 36, `EAST` 52, `WEST` 68, `CAPITAL` 96.
* Battle: `power = count * attack`. If `power > defense` the territory is captured, the unit loses `ceil(defense / attack)` soldiers and the empire gains `defense // 2` gold. Otherwise the unit loses `(defense - power) // attack + 1` soldiers and the territory defense drops by `power // 2`.
* All arithmetic is integer; nothing depends on time, randomness or external files.
* Errors print `ERR <CODE>` and never abort the session.
* At most 48 live units, undo history depth 32.
