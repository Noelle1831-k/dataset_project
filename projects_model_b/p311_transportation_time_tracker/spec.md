# Transportation Time Tracker (Model-B)

A headless stdin/stdout travel-time ledger. Every estimate uses integer arithmetic
only; no clocks, random values or external files are consulted.

## Protocol

One command per line. Commands and field keys are case-insensitive only for the
command word; values are canonical lowercase tokens. Blank lines are ignored.
`EXIT`, `QUIT` or end-of-input stop the engine with exit status 0. Errors are
reported as a single `ERR ...` line and never terminate the loop.

Fields are whitespace-separated `key=value` tokens. Duplicate, missing, unknown,
malformed and out-of-range fields produce deterministic error codes.

## Trip record

* `id`: 1..24 characters, starts alphanumeric, then alphanumeric, `_` or `-`.
* `mode`: `walk`, `bike`, `car`, `bus` or `train`.
* `distance_m`: integer `0..1000000`.
* `base_min`: integer `0..1440`.
* `traffic_bps`: integer `0..10000` (traffic multiplier in basis points).
* `wait_min`: integer `0..1440`.
* Status: `planned` -> `active` -> `done`.
* `actual_min`: integer `0..10000`, present only after completion.

## Estimate

Mode speeds are metres per hour: walk 5000, bike 15000, car 30000, bus 20000,
train 60000. Travel minutes are ceiling distance / speed. Traffic is applied only
to `car` and `bus`:

```
travel = ceil(distance_m * 60 / speed)
factor = traffic_bps for car/bus, else 0
adjusted = ceil(travel * (10000 + factor) / 10000)
estimate_min = base_min + wait_min + adjusted
```

## Commands and success output

* `REGISTER id=... mode=... distance_m=... base_min=... traffic_bps=... wait_min=...`
  -> `OK REGISTER id=... status=planned estimate_min=N`
* `UPDATE id=...` plus at least one of the five mutable fields
  -> `OK UPDATE id=... estimate_min=N` (completed trips are immutable)
* `START id=...` -> `OK START id=... status=active estimate_min=N`
* `COMPLETE id=... actual_min=...` -> `OK COMPLETE id=... status=done actual_min=N delta_min=N`
  followed by `ALERT id=... late_min=N` when actual exceeds estimate by at least one.
* `REMOVE id=...` -> `OK REMOVE id=...`
* `FILTER [mode=] [status=] [min_distance_m=] [max_distance_m=] [sort=id|distance|estimate|actual] [order=asc|desc] [limit=1..100]`
  -> `FILTER count=N` and one `TRIP ...` line per row. Missing actual values sort as -1.
* `REPORT` -> one aggregate line with trips, statuses, distance, estimate and actual totals/averages plus late count.
* `ROLLBACK steps=1..1000` -> restores the latest state-changing commands, up to the
  available journal depth: `OK ROLLBACK steps=N restored=M`.

Tie-breaking is always by ascending trip id, including descending primary sorts.
`FILTER` limits select the first rows after sorting.
