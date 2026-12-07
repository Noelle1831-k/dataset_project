# Office Meeting Room Scheduler

The engine reads one command per line from standard input. Blank lines are ignored.
`QUIT` and end-of-file terminate with exit code 0. Every other malformed or rejected
command prints one `ERR <CODE>` line and leaves committed state unchanged.

## Time and money model

The office day is `0..1440` integer minutes. Intervals are half-open `[start, end)`.
All money is integer cents. A booking price is
`rate_per_hour * (end - start) / 60`, using floor division on non-negative values.

## Commands

- `ROOM <room_id> <capacity> <rate_per_hour>` inserts or updates a room.
  IDs are positive, capacity is `1..1000`, and rate is `0..100000`.
  Updating a room may not make its capacity smaller than an existing booking's
  attendee count (`ERR CAPACITY`). Success:
  `OK ROOM <room_id> <capacity> <rate_per_hour> <NEW|UPDATE>`.
- `BOOK <booking_id> <room_id> <start> <end> <attendees>` creates a booking.
  The room must exist, the interval must satisfy `0 <= start < end <= 1440`,
  attendees must fit capacity, and the interval may not overlap an active booking
  in the same room. Success:
  `OK BOOK <booking_id> <room_id> <start> <end> <price>`.
- `CANCEL <booking_id>` removes an active booking. Success: `OK CANCEL <booking_id>`.
- `MOVE <booking_id> <room_id> <start> <end>` reschedules a booking atomically.
  It keeps the attendee count and validates the new room, interval, capacity,
  and overlap against every other booking. Success:
  `OK MOVE <booking_id> <room_id> <start> <end> <price>`.
- `QUERY <room_id> <start> <end>` lists bookings in a room intersecting the query
  interval, ordered by start, then booking ID. Output is
  `OK QUERY <count>` followed by `B <booking_id> <start> <end> <attendees> <price>`.
- `RANK <k>` ranks every room by booked minutes descending, revenue descending,
  then room ID ascending. At most `k` rooms are printed. Output is
  `OK RANK <count>` followed by
  `R <position> <room_id> <minutes> <bookings> <revenue>`.
- `STATS` reports `OK STATS <rooms> <bookings> <minutes> <revenue> <average>
  <median> <busiest_room> <utilization_bp>`. Average and median are integer
  minutes. Busiest room uses minutes, then room ID; it is `-1` when no rooms
  exist. Utilization is basis points of the total available room-day minutes.
- `UNDO` restores the complete state before the most recent successful mutation
  and prints `OK UNDO <ROOM|BOOK|CANCEL|MOVE>`.

## Errors

`SYNTAX`, `ARG`, `RANGE`, `TIME`, `CAPACITY`, `OVERLAP`, `DUP_BOOKING`,
`ROOM_NOT_FOUND`, `BOOKING_NOT_FOUND`, `NO_UNDO`, `UNKNOWN`.
