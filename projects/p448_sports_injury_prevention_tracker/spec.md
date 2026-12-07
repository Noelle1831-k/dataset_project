# Sports Injury Prevention Tracker

Line protocol: one command per line, EOF/`QUIT` exits 0, blank lines ignored.
All ids/names/sports are tokens of up to 31 chars (`[A-Za-z0-9_-]`), case-sensitive.
Numbers are exact integers; there is no floating point output.

## Model
Athlete: id, name, sport, age (10..90), level (1..5), plan_secs (0..1800), plan_value.
Exercise: id, name, sport, secs (30..600), load (1..10); at most 128 exercises.
Injury: id, athlete id, type, severity (1..10), days (0..3650), recovery (0..100).
Stacks: history keeps the last 200 mutating commands.

## Commands
- `ATHLETE <id> <name> <sport> <age> <level>` -> `OK ATHLETE <id>`
- `EXERCISE <id> <name> <sport> <secs> <load>` -> `OK EXERCISE <id>` (`ERR LIMIT` past 128)
- `INJURY <iid> <athlete> <type> <severity> <days>` -> `OK INJURY <iid>` (recovery starts 0)
- `PROGRESS <iid> <delta>` -> `OK PROGRESS <iid> <recovery>`; result must stay in 0..100
- `ROUTINE <athlete> <budget_secs>` -> `ROUTINE <id> <count> <secs> <value> <ids|->`
  knapsack over exercises whose sport equals the athlete sport: weight=secs,
  value=`load*100 + secs//10`, budget 60..1800, exact DP, items processed by
  ascending exercise id and ties keep the earlier choice. Stores plan_secs/plan_value.
- `STATUS <athlete>` -> `STATUS <id> <name> <sport> <age> <level> <injuries> <avg_sev> <days> <avg_rec> <score>`
- `RANK <sport> <k>` -> `RANK <sport> <n> <id:score,...|->`; order score desc then id asc.
- `LIST <sport>` -> `LIST <sport> <n> <id,id,...|->`; order id asc.
- `STATS` -> `STATS <athletes> <exercises> <injuries> <avg_sev> <avg_rec> <days>`
- `UNDO` -> `OK UNDO <KIND>`; restores the state before the last mutation.

Score (non-negative): `level*100 + recovery*2 + plan_value//10 - sum_sev*25 - total_days//2`,
recovery is `100` when the athlete has no injuries, otherwise floor mean of recoveries.
Averages are floor division of non-negative sums.

## Errors (printed, exit 0, no state change)
`ERR ARG` bad token type/count/range, `ERR DUP` duplicate id, `ERR NOENT` unknown id,
`ERR RANGE` progress outside 0..100, `ERR LIMIT` capacity, `ERR NOHIST` empty undo,
`ERR CMD` unknown command.
