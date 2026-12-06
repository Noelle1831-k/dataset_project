# Roleplay Kingdom — CLI Simulation Spec

Turn-based, deterministic kingdom simulator. Pure `stdin` -> `stdout` line
protocol. Blank lines are ignored. `QUIT` or EOF exits with code `0`.
All arithmetic is exact integer arithmetic; no floating point is used anywhere.

## State
`gold, food, wood, stone, turn, army, wins, territories` plus a dictionary of
structures keyed by id (max `256`). `prestige = wins*100 + territories*50 + count*10`.

Commands before a successful `INIT` answer `ERR NO_INIT`.

## Commands

### INIT `<gold> <food> <wood> <stone>`
Resets the whole kingdom (structures, army, turn, wins, territories, history).
Each value `0..1000000`. Output `OK INIT <gold> <food> <wood> <stone>`.

### BUILD `<id> <KIND> <gold> <wood> <stone> <income>`
`id`: 1..32 ASCII alnum/underscore chars, unique in the kingdom.
`KIND` in `FARM` (food income), `MINE` (gold income), `LUMBER` (wood income),
`QUARRY` (stone income). Costs `0..100000`, `income` `1..10000`.
Costs are deducted from the treasury. Errors: `ERR BAD_ID`, `ERR UNKNOWN_KIND`,
`ERR DUP_ID`, `ERR CAPACITY`, `ERR INSUFFICIENT_RESOURCES`.
Output `OK BUILD <id> <kind> <score>` where
`score = income*100 + (gold+wood+stone)*10 - (turn - build_turn)`.

### RECRUIT `<units>`
`units` `1..100000`. Costs `5` gold and `2` food per unit.
Army ceiling `500000`. Errors: `ERR CAPACITY`, `ERR INSUFFICIENT_RESOURCES`.
Output `OK RECRUIT <units> <army>`.

### RAID `<target_power> <units>`
`target_power` `0..1000000`, `units` `1..100000`, and `units <= army`.
`attack = units*2`.
* win when `attack >= target_power`: `gold += target_power*10`,
  `food += target_power*5`, `losses = target_power/4` (floor, non-negative),
  `army -= losses`, `wins += 1`, `territories += 1`.
  Output `OK RAID WIN <gold> <food> <army> <wins> <territories>`.
* lose otherwise: `army -= units`, `gold = max(0, gold - target_power*2)`.
  Output `OK RAID LOSE <gold> <army> <wins> <territories>`.
Errors: `ERR NO_ARMY`, `ERR INSUFFICIENT_ARMY`.

### TICK `<n>`
`n` `1..1000`. For each of the `n` turns: `turn += 1`, `gold += 10`,
`food += 5`, then every structure adds its income to its kind's resource.
Upkeep is `army/2` (floor) food per turn: if affordable it is subtracted,
otherwise `food = 0` and `shortage` units disband (clamped at the army size).
Output `OK TICK <turn> <gold> <food> <wood> <stone> <army>`.

### UNDO
Restores the state captured before the most recent journaled command
(`BUILD`, `RECRUIT`, `RAID`, `TICK`). `INIT` clears the journal because it
rebuilds the kingdom from scratch. History keeps at most 512 entries,
dropping the oldest first. `UNDO` itself is not undoable.
Output `OK UNDO <turn>`. Error: `ERR NO_HISTORY`.

### REPORT `<SUB>`
* `REPORT STATE` -> `STATE <turn> <gold> <food> <wood> <stone> <army> <count> <wins> <territories> <prestige>`
* `REPORT TOP <k>` (`k` `1..256`) -> for each ranked structure
  `TOP <rank> <id> <kind> <score>` sorted by score desc then id asc, else `TOP_EMPTY`.
* `REPORT QUERY <KIND|ALL> <min_income>` -> rows sorted by id asc,
  each `ROW <id> <kind> <income> <score>`, then `COUNT <n>`.
* `REPORT STATS` ->
  `STATS <count> <total_income> <mean> <median> <max> <min> <total_cost> <army> <upkeep> <wins> <turn> <outliers>`
  with `mean = total_income/count` (floor), `median = incomes_sorted[(count-1)/2]`,
  zeros when there are no structures, and `outliers` counting structures whose
  income is greater than `mean*2`.
Error: `ERR SUBCOMMAND`.

## Errors
Every rejection prints one `ERR <CODE>` line on stdout and keeps the state
untouched; the process still exits `0`.
