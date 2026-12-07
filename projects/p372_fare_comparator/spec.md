# Fare Comparator

A deterministic stdin-to-stdout transportation fare engine. All money values are integer cents and all discounts use basis points (bp).

## Entities

- Plan: unique id, mode (`PUBLIC`, `RIDESHARE`, `TAXI`), base cents, per-kilometre cents, per-minute cents, and a discount in basis points (`0..9000`).
- Trip: unique id, distance in metres, duration in seconds, and passenger count (`1..8`).

## Commands

- `ADD <id> <mode> <base> <per_km> <per_min> <discount_bp>`: create a plan.
- `UPDATE <id> <base> <per_km> <per_min> <discount_bp>`: replace a plan's numeric terms.
- `DEL <id>`: remove a plan.
- `TRIP <id> <distance_m> <duration_s> <passengers>`: create a trip.
- `COMPARE <trip_id> [mode|ALL] [limit]`: rank matching plans by total fare, then id; print the requested top list.
- `STATS [mode|ALL]`: aggregate fares for every current trip/plan pair.
- `UNDO [steps]`: restore the last `steps` state-changing operations (`ADD`, `UPDATE`, `DEL`, `TRIP`).

Blank lines are ignored. `QUIT` and end-of-input terminate with exit code 0.

## Fare arithmetic

`km = ceil(distance_m / 1000)`, `minutes = ceil(duration_s / 60)`.

`subtotal = base + per_km * km + per_min * minutes`.

`discounted = floor(subtotal * (10000 - discount_bp) / 10000)`.

`total = discounted * passengers`.

All arithmetic is non-negative integer arithmetic.

## Output

Successful mutations print `OK <op> <id>`. Comparisons print `COUNT`, one `RANK` line per shown plan, then `BEST`. Statistics print seven labelled integer lines. Errors print `ERR <CODE>` and never terminate the process.
