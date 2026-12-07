# TransportTracker CLI Specification

All input is read line by line from stdin. Blank lines are ignored. `QUIT` or end of
file exits with status 0. Every command prints either a deterministic result or an
`ERR <CODE>` line. Invalid input never terminates the process. Tokens are separated
by arbitrary whitespace. IDs are ASCII strings of 1..16 characters from
`A-Z a-z 0-9 _ -`, compared and sorted lexicographically (byte order). Modes are
`bus`, `train`, `taxi`. Lines are 1..8 alphanumeric characters.

Records have fixed fields: `id mode line capacity x y fare`. Coordinates are in
`0..10000`, capacity in `1..400`, and fare in `0..50000` integer cents. At most 200
records may be active. The undo stack retains the most recent 32 successful
mutations.

## Commands

### ADD id mode line capacity x y fare
Creates a record. Output `OK ADD <id>`.

### UPDATE id capacity x y fare
Updates the mutable fields while preserving id, mode, and line. Output
`OK UPDATE <id>`.

### DEL id
Deletes the record. Output `OK DEL <id>`.

### RANK x y mode k
Ranks matching active records (`mode` is one of the three modes or `*`) by the
integer score `fare + 2 * floor_sqrt((vx-x)^2 + (vy-y)^2)`, then by fare, then by
ascending id. `k` is in `1..50`. Output:

```
RANK <count>
<id> <mode> <line> <score> <fare> <distance> <capacity>
```

A count of zero is valid and has no following rows.

### TRIP sx sy dx dy mode budget
Considers matching active records. For a vehicle at `(vx, vy)`:

```
walk = |vx-sx| + |vy-sy|
ride = |vx-dx| + |vy-dy|
cost = fare + 3*walk + 5*ride
wait = bus:6, train:4, taxi:1
speed = bus:20, train:50, taxi:35
eta = 3*walk + (12*ride)/speed + wait
```

The divisions are non-negative floor divisions. Keep candidates with
`cost <= budget`, order by cost, then eta, then id, and return at most three:

```
TRIP <count>
<id> <mode> <line> <cost> <eta> <walk> <ride>
```

If no candidate qualifies, print `NO_ROUTE`.

### STATS
Prints network aggregates in this exact order:

```
COUNT <n>
TOTAL_CAPACITY <sum>
FARE_SUM <sum>
FARE_MEAN <floor(sum/n), 0 when empty>
FARE_MEDIAN <lower median, 0 when empty>
LINES <number of distinct lines>
MODE bus <count> <capacity_sum> <fare_sum>
MODE train <count> <capacity_sum> <fare_sum>
MODE taxi <count> <capacity_sum> <fare_sum>
```

The lower median is the element at zero-based index `(n-1)//2` of ascending fares.

### UNDO
Reverses the latest successful mutation and prints `OK UNDO ADD <id>`,
`OK UNDO UPDATE <id>`, or `OK UNDO DEL <id>`. Failed commands are not recorded.
An empty history prints `ERR EMPTY_HISTORY`.

## Error Codes

`ERR SYNTAX` wrong token count, `ERR UNKNOWN` unknown command, `ERR ID` malformed
id, `ERR MODE` unsupported mode, `ERR LINE` malformed line, `ERR ARG` malformed or
out-of-range integer, `ERR DUP_ID` duplicate add, `ERR NOT_FOUND` missing record,
`ERR CAPACITY` active-record limit reached, `ERR EMPTY_HISTORY` no undo entry.
Arguments are fully validated before lookup/capacity checks.
