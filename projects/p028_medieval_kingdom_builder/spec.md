# Medieval Kingdom Builder — Deterministic CLI Simulation

Turn-based kingdom management over a pure stdin/stdout line protocol.
Every state change is exact integer arithmetic; no clocks, no randomness.

## Model

Resources: `gold`, `food`, `stone`, `prestige`, `defense`, `army`.
Each building has `name` (1..16 chars of `a-z0-9_`), `type`, `level` (1..5)
and the resources invested so far.

| type     | gold | food | stone | per-tick yield per level        |
|----------|------|------|-------|---------------------------------|
| castle   | 40   | 0    | 30    | prestige +6, defense +4         |
| farm     | 10   | 0    | 5     | food +8                         |
| market   | 20   | 0    | 10    | gold +7                         |
| mine     | 25   | 5    | 0     | stone +6                        |
| barracks | 15   | 10   | 5     | army +3                         |

Upgrade L -> L+1 costs `base_cost * L` of every resource. Level cap 5.
Demolish refunds `invested / 2` (floor) per resource.

## Commands

- `INIT <gold> <food> <stone>` — fresh kingdom, tick 0, empty history.
- `BUILD <name> <type>` — pay level-1 cost, add building.
- `UPGRADE <name>` — pay `base * level`, level + 1.
- `DEMOLISH <name>` — refund half of invested, remove building.
- `TICK <n>` — advance 1..1000 ticks.
- `UNDO` — restore the snapshot before the latest state change.
- `STATE` — one-line summary with kingdom score.
- `LIST` — buildings sorted by name, then `END count=<n>`.
- `RANK <k>` — top-k by score desc, name asc, then `END shown=<m> total=<n>`.
- `STATS` — resource, aggregate and per-type report ending with `END`.
- `QUIT` — exit 0 (blank lines are ignored).

## Tick step (repeated n times)

1. every building produces its per-level yield multiplied by level;
2. upkeep: `food -= sum(levels) + army / 5`; if food goes below zero it is
   clamped to 0, prestige drops by 2 (floor 0);
3. every 7th tick a harvest adds `12 + 4 * farms` food;
4. every 11th tick a raid compares `defense` against `8 + 3 * (tick / 11)`;
   success gives +5 prestige, failure halves gold and drops 3 prestige;
5. gold is clamped to zero.

## Errors

All errors print `ERR <CODE>` and keep the process alive with exit code 0:
`ERR ARG`, `ERR CMD`, `ERR INIT`, `ERR DUP`, `ERR MISSING`, `ERR RESOURCE`,
`ERR RANGE`, `ERR MAXLEVEL`, `ERR NOHISTORY`.
