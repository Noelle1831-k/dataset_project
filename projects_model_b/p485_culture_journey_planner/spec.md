# Culture Journey Planner — Model B protocol

State is a registry of cultural sites keyed by unique id. Ratings are integers 0..100,
costs are integer cents 0..1000000. All output is line-oriented and deterministic.

- `REGISTER id country city category rating cost` -> `OK REGISTER id`
- `UPDATE id field value` (field: country|city|category|rating|cost) -> `OK UPDATE id field`
- `REMOVE id` -> `OK REMOVE id`
- `ROLLBACK [n]` -> `OK ROLLBACK n size` (default 1, n >= 0)
- `FILTER key=value...` keys: country, category, min_rating, max_cost, sort=rating|cost|id, order=asc|desc, limit=1..100
- `LEADERBOARD [k]` -> ranked score `rating*100 + (1000000-cost)//1000`
- `REPORT` -> integer totals/mean/lower-median/p90 and category counts
- `INSPECT id` -> canonical site line
- `EXIT` or `QUIT` or EOF stops with code 0.

Errors print one line `ERR CODE` and never terminate the process.
