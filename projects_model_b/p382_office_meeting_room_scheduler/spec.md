# Office Meeting Room Scheduler (Model B)

## Protocol
One command per line, stdin to stdout. Whitespace separates the command from
`key=value` arguments. Blank lines are ignored. `EXIT`, `QUIT`, or EOF stops
with exit code 0. Invalid input prints one `ERR <CODE>` line and processing
continues. All arithmetic is exact integer arithmetic; the scheduling week is
`[0, 10080)` minutes.

## Commands
- `ADD_ROOM room=ID capacity=N floor=N` creates a room. Room ID is 1-12
  uppercase alphanumeric/underscore/hyphen characters; capacity is 1..50 and
  floor is 0..50. Duplicate IDs are rejected.
- `BOOK room=ID start=N duration=N host=ID` reserves a half-open interval
  `[start, start+duration)`. Duration is 15..480 and the interval must fit in
  the week. Host is 1..16 alphanumeric/underscore/hyphen characters. Overlap
  with an active booking is rejected. Booking IDs are `B1`, `B2`, ... in
  commit order.
- `CANCEL booking=ID` removes an active booking.
- `FIND start=N duration=N seats=N [floor=N]` lists rooms that can seat the
  group and have no overlap. Ordering is floor, capacity, then room ID,
  ascending.
- `ROLLBACK steps=N` restores the full state preceding the last N successful
  mutations (room creation, booking, cancellation). N must be within history.
- `INSPECT room=ID` reports capacity, floor, active booking count, booked
  minutes, and utilization in basis points over the whole week.
- `LEADERBOARD k=N [from=N to=N]` ranks rooms by active booked minutes
  clipped to `[from, to)`, descending; ties use room ID ascending. `k` is
  1..50 and the default window is the whole week.

## Output
Success lines begin with `OK`. `ADD_ROOM` echoes `ROOM <id> capacity=... floor=...`;
`BOOK` echoes `BOOK <bid> room=... start=... end=... host=...`; `CANCEL` echoes
`CANCEL <bid> room=...`; `FIND` starts `OK FIND count=N` then `ROOM ...` rows;
`ROLLBACK` reports applied steps; `INSPECT` reports `util_bp`; `LEADERBOARD`
starts `OK LEADERBOARD n=N` then `RANK <pos> <id> minutes=... util_bp=...`.
Utilization is `minutes * 10000 / window_minutes`, non-negative floor division.

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR UNKNOWN`, `ERR EXISTS`, `ERR NOT_FOUND`,
`ERR CONFLICT`, `ERR RANGE`, `ERR STATE`, `ERR LIMIT`. Errors never change
state and never terminate the process.
