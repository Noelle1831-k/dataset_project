# City Traffic Manager — Model-B engine

Deterministic stdin/stdout line protocol. Each non-empty line is one command; blank lines are ignored; `EXIT` or `QUIT` prints `BYE` and terminates with status 0. Unknown or invalid input prints one `ERR <CODE>` line and never aborts the session.

## State
The engine owns at most `cap` network assets (default 100). An asset has a unique id, kind (`road`, `signal`, `transit`), zone (`north`, `south`, `east`, `west`), flow (vehicles/interval), and capacity (>0). `util = floor(flow * 10000 / capacity)` basis points. Levels: `LOW <= 6000`, `MEDIUM <= 8500`, `HIGH <= 10000`, otherwise `CRITICAL`. Priority mode raises alerts earlier: alerts are assets with `util > 8500` in balanced mode and `util > 7000` in priority mode.

## Commands (key=value arguments)
- `INIT cap=<1..1000> mode=<balanced|priority>` — reset assets/history/tick.
- `ADD id=<token> kind=<kind> zone=<zone> flow=<0..1000000> capacity=<1..1000000>` — create; `OK ADD id=... util=... level=...`.
- `UPDATE id=<token> flow=<n> [capacity=<n>] [zone=<zone>]` — mutate; same OK shape.
- `REMOVE id=<token>` — `OK REMOVE id=...`.
- `FILTER [kind=] [zone=] [level=] [min_util=] [max_util=] [sort=id|util] [order=asc|desc] [k=<0..1000>]` — first line `FILTER matched=N shown=M`, then `ASSET ...` lines; sort tie-break is id ascending.
- `REPORT` — `REPORT tick=... cap=... mode=... assets=... flow=... capacity=... mean_util=... median_util=... peak=... peak_util=... alerts=... history=...`.
- `ROLLBACK [n=<1..100>]` — undo the last n mutations; `OK ROLLBACK n=... tick=...`.
- `EXIT` / `QUIT` — `BYE`, exit 0.

Errors: `ERR SYNTAX`, `ERR ARG`, `ERR UNKNOWN`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR CAPACITY`, `ERR ROLLBACK`. Process exit is always 0 for handled input. IDs match `[A-Za-z0-9_-]{1,16}`; numeric arguments are unsigned decimal integers.
