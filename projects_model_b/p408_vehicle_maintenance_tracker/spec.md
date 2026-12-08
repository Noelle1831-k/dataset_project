# Vehicle Maintenance Tracker (Model B)

A headless stdin/stdout ledger for a small vehicle fleet. Every command is a
single whitespace-separated line: an uppercase verb followed by `key=value`
tokens. Blank lines are ignored. `EXIT`, `QUIT`, or EOF ends the session with
exit status 0. Invalid input prints `ERR <CODE>` and leaves state unchanged.

## Commands

- `REGISTER id=<id> make=<name> year=<int> mileage=<int> interval=<int>`
  Adds a vehicle. There can be at most 64 vehicles. `next_due` starts at
  `mileage + interval`.
- `SERVICE id=<id> type=<oil|tire|brake|inspection> km=<int> cost=<int>`
  Records service at the supplied odometer reading. `km` cannot decrease and
  cost is a non-negative integer. The due point advances by one fixed interval;
  a late service can therefore leave the vehicle already overdue.
- `DUE [id=<id>]`
  With an id, prints one due line. Without one, prints every vehicle in
  ascending remaining mileage then id order, followed by a fleet summary.
- `HISTORY id=<id>`
  Prints service records newest first, then a closing total line.
- `REPORT [year_min=<int>] [year_max=<int>] [type=<type>] [limit=<int>]`
  Filters by model year and, optionally, service type. Prints integer cost
  rollups and the top vehicles ranked by matching service count, cost, and id.
- `ROLLBACK steps=<int>`
  Undoes the most recent `steps` mutations. There is no partial rollback: an
  out-of-range request changes nothing.

## Due status

`remaining = next_due - mileage`. The status is `OVERDUE` when remaining is
non-positive, `SOON` when `remaining <= interval / 4` (integer floor), and
`OK` otherwise.

## Numeric rules

All arithmetic is signed 64-bit integer arithmetic; there are no floating
point values. `avg_cost` uses non-negative floor division. `median_cost` is the
lower median. `p90_cost` uses the nearest-rank position
`ceil(90 * n / 100) - 1`, computed with integers.

## Error codes

`SYNTAX`, `ARG`, `VALUE`, `RANGE`, `EXISTS`, `NOT_FOUND`, `CAPACITY`.
Errors use exit status 0, so a later valid command can recover the session.
