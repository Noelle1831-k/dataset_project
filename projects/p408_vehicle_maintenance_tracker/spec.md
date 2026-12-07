# Vehicle Maintenance Tracker

Line-oriented, deterministic maintenance scheduling engine. Input is read from standard input until `QUIT`
or end of file. Blank lines are ignored. Every malformed or invalid request prints one `ERR <CODE>` line and
processing continues with exit code 0.

## State

A vehicle has an identifier, a service interval in miles, an odometer, the mileage of its last service, a
next-due mileage, a total maintenance cost in cents, and an ordered service-event list. Costs and mileages
are integers (never floating point). Vehicles are indexed by identifier.

## Commands

- `ADD <id> <interval> <odometer>` registers a vehicle. `interval` is 1..1,000,000, odometer 0..2,000,000,000.
  The first due mileage is `interval`. Output: `OK ADD <id> <next_due>`.
- `SERVICE <id> <mileage> <cost> <type>` records a service at the current or a later odometer reading. Type is
  `OIL`, `TIRE`, `BRAKE`, or `INSPECT`; cost is 0..1,000,000,000 cents. It updates the odometer and sets the
  next due to `mileage + interval`. Output: `OK SERVICE <id> <next_due> <total_cost> <event_count>`.
- `DRIVE <id> <miles>` advances the odometer by 1..1,000,000,000 miles (capped at 2,000,000,000). Output:
  `OK DRIVE <id> <odometer> <DUE|SOON|OK>`, where SOON means at most 500 miles remain.
- `DUE <window>` lists vehicles whose remaining mileage is at most `window`, sorted by remaining mileage then
  identifier. Negative remaining values denote overdue vehicles. First line `DUE <count>`, then
  `D <id> <remaining> <next_due>` rows.
- `HIST <id>` prints `HIST <id> <events> <total_cost> <avg_cost> <median_cost> <last_type>` followed by
  `E <mileage> <cost> <type>` rows newest first (mileage descending, then event sequence descending).
  Averages and the even-count median use floor integer division.
- `RANK <k>` ranks all vehicles by total cost descending, service count descending, then identifier ascending,
  and displays at most `k` rows. The summary line is
  `RANK <shown> <fleet_events> <fleet_cost> <fleet_avg_cost>`, followed by
  `V <rank> <id> <cost_per_1000_miles> <total_cost> <event_count>`. Cost per 1000 miles is
  `total_cost * 1000 / max(odometer, 1)` with floor division.
- `UNDO` rolls back the most recent successful ADD, SERVICE, or DRIVE. Output `OK UNDO <KIND>`, or
  `ERR EMPTY` when no action is available.

## Error codes

`ERR ARGS` wrong token count, `ERR ID` invalid identifier, `ERR INT` non-integer numeric field,
`ERR RANGE` out-of-range numeric value, `ERR TYPE` unknown service type, `ERR DUP` duplicate vehicle,
`ERR NOENT` unknown vehicle, `ERR CMD` unknown command, `ERR EMPTY` empty undo stack.

Identifiers are ASCII alphanumeric plus `_` and `-`, length 1..20. Commands are case-sensitive uppercase.
