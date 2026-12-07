# Traffic Predictor Plus (Model B)

A deterministic, integer-only traffic forecasting and route engine.

## Protocol
One command per line, `key=value` arguments separated by spaces. Blank lines are
ignored. `EXIT` and `QUIT` terminate with status 0. Every malformed request prints
one `ERR <CODE>` line and leaves the engine alive. Commands are case-sensitive.

## Commands
- `REGISTER id= from= to= length= speed= capacity= [volume=] [incidents=] [status=open|closed]`
- `UPDATE id= [from=] [to=] [length=] [speed=] [capacity=] [volume=] [incidents=] [status=]`
- `REMOVE id=`
- `ROLLBACK [n=1]` reverses the most recent successful mutations.
- `PREDICT id= [horizon=1]`
- `ROUTE from= to= [horizon=1]` uses directed segments and predicted travel time.
- `REPORT [status=open|closed] [min_congestion=] [sort=id|congestion|delay|volume] [limit=]`

## Numeric model
All arithmetic is non-negative integer arithmetic. Demand factors are basis points
for horizons 1..24. Pressure is `predicted_volume * 10000 / capacity`; incidents add
`900` bps each; congestion is capped at `10000`. Base travel time is
`length * 3600 / (speed * 1000)`; predicted delay adds `base * congestion / 10000`.

Levels: `free` below 4000, `moderate` below 6500, `heavy` below 8500, else `severe`.

## Error codes
`SYNTAX`, `BOUNDS`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`, `STATE`, `UNKNOWN`.
