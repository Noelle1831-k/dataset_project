# Hotel Manager (p197_hotel_manager)

Deterministic, turn-based hotel management CLI. Pure stdin -> stdout line protocol.
Blank lines are ignored. `QUIT` or EOF exits with code 0.

## Commands

All numeric values are non-negative safe integers. Invalid input prints `ERR <CODE>` on
stdout and the engine continues (exit code stays 0).

1. `INIT <rooms> <capital>` — reset all state; create `<rooms>` rooms (ids R1..Rn),
   each standard class with base price 100. Capital = `<capital>`.
2. `ADDROOM <class> <basePrice>` — class in `STD|SUP|DLX`; appends next room id.
   Costs 50 capital. Errors: `ERR CLASS`, `ERR ARG`.
3. `BOOK <roomId> <nights> <guestName>` — create a pending booking; nights 1..30.
   Errors: `ERR ROOM`, `ERR ARG`, `ERR BUSY`.
4. `CHECKIN <bookingId>` — pending -> occupied; increments guest counter.
   Errors: `ERR BOOKING`, `ERR STATE`.
5. `CHECKOUT <bookingId> <rating>` — occupied -> closed; revenue += nights*price,
   rating 1..5, occupancy counter updated. Errors: `ERR BOOKING`, `ERR STATE`, `ERR RATING`.
6. `PRICE <roomId> <newBase>` — update base price (10..500). Errors: `ERR ROOM`, `ERR ARG`.
7. `STAFF <name> <wage>` — hire staff member; wage 10..400. Errors: `ERR ARG`, `ERR DUP`.
8. `UNDO` — revert the last mutating command (INIT excluded); `ERR UNDO` when empty.
9. `QUERY <what>` — `rooms` | `bookings` | `staff` | `room <id>` | `booking <id>`.
10. `RANK [revenue|nights|rating] <k>` — deterministic ranking; errors `ERR ARG`.
11. `STATS` — aggregate report line.
12. `STATE` — one-line state digest.

## Output conventions

- `OK <detail>` for successful mutations.
- `ROOM <id> <class> <base> <state>` for room queries.
- `BOOKING <id> <room> <nights> <guest> <state> <rating>` for booking queries.
- `STAFF <name> <wage>` for staff queries.
- `RANK <n> <key> <id> <score>` lines, one per ranked entity.
- `STATS rooms=<n> occupied=<n> revenue=<n> bookings=<n> rating=<n> staff=<n>`
- `ERR <CODE>` for any invalid input.

## Determinism

Integer arithmetic only. Ties break by ascending id (lexicographic). No time, no RNG.
