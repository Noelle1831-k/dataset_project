# Quest Progress Visualization - Model B CLI

Pure stdin -> stdout engine. Blank lines are ignored; `EOF`, `EXIT`, `QUIT` terminate with status 0.
All numbers are integers. Invalid input prints one `ERR <CODE>` line and never aborts the engine.

## Commands

- `REGISTER <quest_id> <reward> <targets_csv>` - create an ACTIVE quest. `quest_id` is 1..16 alphanumerics plus `_`/`-`, starting alphanumeric. `reward` is 0..100000. `targets_csv` is 1..4 comma-separated targets in 1..1000.
- `ADVANCE <quest_id> <objective_no> <amount>` - add to one 1-based objective, capped at its target. `amount` is 1..1000. Only ACTIVE quests with an unfinished objective accept progress. Reaching every target changes status to READY and emits `ALERT READY id=<id>`.
- `COMPLETE <quest_id>` - complete a READY quest and add its reward to account XP.
- `ROLLBACK <steps>` - restore the state `steps` mutations back (clamped at revision zero). Snapshot history after the restored point is discarded. `steps` is 1..100.
- `FILTER <key=value>...` - query quests. Keys: `status` (ACTIVE|READY|COMPLETED), `min`/`max` reward bounds, `sort` (reward|progress|id), `dir` (asc|desc), `limit` (1..50). Defaults: sort=id, dir=asc, limit=50. Sorting always uses quest id ascending as the tie-breaker.
- `LEADERBOARD <n>` - top `n` (1..10) quests by reward descending, then id ascending.
- `REPORT` - aggregate integer metrics.

Progress is `(sum(progress) * 10000) / sum(targets)` using non-negative floor division (basis points).
Mean uses floor division. Median of an even sample is the floor of the two middle values' sum divided by two.
Completion rate is `completed * 10000 / quests`. Outliers are quests whose reward exceeds `mean_reward + 1000`.

## Output norms

Successful mutations: `OK <COMMAND> ...`; queries start with a header then stable, sorted records. Empty state queries print `ERR EMPTY`.
Error codes: `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR STATE`, `ERR FULL`, `ERR EMPTY`, `ERR COMMAND`.
