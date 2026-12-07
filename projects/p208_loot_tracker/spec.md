# p208_loot_tracker — Loot Tracker CLI

Pure `stdin` -> `stdout` line protocol. Blank lines are ignored. `QUIT` or EOF exits `0`.
Illegal input prints a single `ERR <CODE>` line and the engine continues with exit code `0`.

## Item record
`id` positive int (1..999999), unique. `name`/`cat` tokens of 1..24 chars from `[A-Za-z0-9_-]`.
`qty` 0..9999, `value` 0..999999 (unit value), `expires` 0..99999 (remaining ticks).
`total = qty * value`. An item is EXPIRED when `expires == 0`, otherwise ACTIVE.

## Commands
1. `ADD id name cat qty value expires` -> `OK ADD <id> <total>` ; duplicate id -> `ERR DUP_ID`
2. `UPDATE id qty value expires` -> `OK UPDATE <id> <total>` ; unknown id -> `ERR NO_ID`
3. `REMOVE id` -> `OK REMOVE <id>` ; unknown id -> `ERR NO_ID`
4. `UNDO` -> `OK UNDO <kind>` (kind in ADD/UPDATE/REMOVE/TICK) ; empty stack -> `ERR EMPTY_HISTORY`
5. `TICK n` (n 1..10000) -> `OK TICK <n> <newly_expired>` then `EXPIRE <id>` (id asc)
   then `WARN <id> <expires>` for 0 < expires <= 3 (expires asc, then id asc)
6. `LIST cat sort limit substr` -> `LIST <printed>` then per item
   `<id> <name> <cat> <qty> <value> <total> <expires> <ACTIVE|EXPIRED>`
   `cat` is a category name or `ALL`; `substr` is `-` for no filter, else case-insensitive
   substring match on name. `sort` in `id|name|value|qty|expires`:
   `id` asc; `name` lexicographic asc then id asc; `value` total desc then id asc;
   `qty` desc then id asc; `expires` asc then id asc. Every key falls back to ascending id.
   `limit` 1..1000 truncates after sorting.
7. `STATS` ->
   `STATS <count> <qty_sum> <value_sum> <active> <expired>`
   `MEAN <floor(value_sum/count)>` (0 when count is 0)
   `MEDIAN <mean of the two middle totals floored>` (sorted totals, 0 when empty)
   `TOP <id> <total>` highest total, smallest id on ties, `TOP 0 0` when empty
   `CATS <n>` then `CAT <cat> <count> <total>` sorted by total desc then cat asc

## Error codes
`ERR CMD` unknown command, `ERR ARG` malformed/out-of-range argument,
`ERR DUP_ID`, `ERR NO_ID`, `ERR EMPTY_HISTORY`.

History keeps the newest 200 mutations; `UNDO` replays the latest inverse exactly
(restores a removed item, restores pre-update fields, deletes a freshly added item,
restores pre-tick expiry values).
