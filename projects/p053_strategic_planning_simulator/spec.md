# Strategic Planning Simulator — CLI Spec

Deterministic tick-based strategy planning engine. stdin -> stdout, line protocol.
Blank lines ignored. `QUIT` or EOF exits 0. All errors print `ERR <CODE>` and exit code stays 0.

## State
- `tick` : integer turn counter, starts 0.
- `budget` : integer resource pool, set by INIT.
- `units` : map id -> {id, name, kind, power (0..1000), cost (>=0), status}
  - status in {ACTIVE, RESERVE, RETIRED}
- `history` : stack of snapshots for UNDO.

## Commands
1. `INIT <budget>` — reset world: tick=0, budget=N (0..1000000000), units empty, history clear.
   Errors: `ERR ARG`, `ERR RANGE`.
2. `ADD <id> <name> <kind> <power> <cost> [ACTIVE|RESERVE]` — id non-empty alnum token (<=16), name token (<=16),
   kind in {INF, ARM, AIR, SEA}, power 0..1000, cost 0..1000000, status defaults to ACTIVE.
   Deduct cost from budget (cost must be <= budget). Errors: `ERR ARG`, `ERR DUP`, `ERR BUDGET`, `ERR RANGE`.
3. `UPDATE <id> <power> <cost>` — adjust existing ACTIVE/RESERVE unit. New cost is charged
   as delta: budget -= (newcost - oldcost). Budget must stay >= 0. Errors: `ERR ARG`, `ERR NOENT`, `ERR BUDGET`.
4. `DELETE <id>` — remove unit, refund its cost to budget. Errors: `ERR ARG`, `ERR NOENT`.
5. `STEP <n>` — advance n ticks (1..1000). Each tick: every ACTIVE unit gains +1 power up to 1000.
   RESERVE units gain +1 power only on even ticks and pay 1 budget upkeep on odd ticks.
   If budget would go negative, budget clamps to 0 and those units auto-RETIRE with power set to 0.
   Errors: `ERR ARG`, `ERR RANGE`.
6. `UNDO` — restore previous snapshot (units, budget, tick). `ERR EMPTY` if stack empty.
7. `LIST [kind]` — list ACTIVE/RESERVE units sorted by id ascending.
   Format `UNIT <id> <name> <kind> <power> <cost> <status>`. Optional kind filter.
   If empty print `EMPTY`. Errors: `ERR ARG`.
8. `TOP <k>` — top k units by (power desc, cost asc, id asc), only ACTIVE.
   Format `RANK <pos> <id> <power>`. Errors: `ERR ARG`, `ERR RANGE`.
9. `EVAL` — campaign readiness score (integer):
   `score = sum(power of ACTIVE) + 3 * count(ACTIVE) - 2 * count(RETIRED)`
   also `avg = total_active_power // max(1,count_active)`, `best = max active power or 0`.
   Output `EVAL <score> <avg> <best>`.
10. `STATS` — `STATS <tick> <budget> <n_active> <n_reserve> <n_retired> <sum_power> <sum_cost>`
    where sums consider ACTIVE+RESERVE only.
11. `QUIT` — exit.

## Determinism notes
All arithmetic integer. No floats. Tie-breaks: power desc, cost asc, id lexicographic asc.
