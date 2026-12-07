# CuisineConnect Model-B CLI

All input is UTF-8 stdin, one command per line. Blank lines are ignored. `EXIT` or `QUIT` ends with status 0. Every malformed command prints one `ERR <CODE>` line and keeps the process alive.

## Commands
- `REGISTER id=<dish> rest=<rest> price=<cents> prep=<min> [tags=a,b]` adds a menu dish. Price and prep are non-negative integers.
- `ORDER id=<order> dish=<dish> [qty=1..9] [mode=delivery|pickup] slot=<0..1440> [note=<token>]` schedules an order. Delivery needs `slot >= prep+15`; pickup needs `slot >= prep+10`. Delivery adds 299 cents.
- `MODIFY id=<order> [qty=..] [mode=..] [slot=..] [note=..]` changes an active order under the same scheduling policy.
- `CANCEL id=<order>` cancels an active order.
- `FILTER [type=dish|order] [id=..] [rest=..] [tag=..] [maxprice=..] [minprep=..] [status=active|cancelled] [mode=..] [sort=price|prep|total|slot|qty|id|rest] [order=asc|desc] [top=1..50]` emits matching records and `END count=<n>`.
- `REPORT [top=1..5]` emits aggregate counters, mean/median/p90 ticket integers, outlier count, and restaurant ranks.
- `ROLLBACK steps=<1..9>` restores a prior state snapshot and reports `OK ROLLBACK steps=<n> state=RESTORED`.

## Determinism
No clocks, floats, RNG, network, or external files. Totals and reporting use integer cents and floor division. All sorting ties resolve by ascending identifier.
