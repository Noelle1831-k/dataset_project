# Rhythm Dance Studio

A deterministic, turn-oriented studio business simulation. Every line is one
command and every response is written to standard output. Blank lines are
ignored; `QUIT` or end-of-file exits with status 0.

## State

Cash is an integer. Instructors have a unique id, one-word display name, skill
0..100, per-session rate, settled sessions, lifetime revenue and a quality
accumulator. Classes have a unique id, one-word title, instructor id, ticket
price, seat capacity, current bookings, settled sessions, revenue, student
count and a quality accumulator. A history stack preserves complete prior
states for rollback.

## Commands

- `INIT cash` resets the studio. Cash is 0..1000000000.
- `HIRE id name skill rate` adds an instructor and charges `100 + 2*rate`.
- `OPEN cid title iid price capacity` adds a class and charges
  `50 + 10*capacity`. The instructor must exist; capacity is 1..20.
- `BOOK cid student` reserves one seat without collecting money.
- `RUN cid` settles a non-empty class. Gross is `price * students`; payroll is
  `rate * ceil(students/5)`. Quality is
  `clamp(60 + skill/2 - 2*students - price/500, 0, 100)`, using integer
  division. Bookings are cleared and the quality sample is recorded.
- `UNDO` restores the state before the most recent successful mutation.
- `QUERY SHOW CLASS id`, `QUERY SHOW INSTRUCTOR id` print a record.
- `QUERY LIST CLASSES [ALL|AVAILABLE|FULL]` and
  `QUERY LIST INSTRUCTORS [ALL|IDLE|ACTIVE]` print sorted filtered records.
- `QUERY TOP CLASSES k` and `QUERY TOP INSTRUCTORS k` rank by revenue
  descending, sessions descending, then id ascending.
- `QUERY STATS` prints cash, population, totals, average quality, median class
  revenue and seat utilization in basis points.

All invalid input prints exactly one `ERR CODE` line and leaves state unchanged.
Codes are SYNTAX, UNKNOWN, DUPLICATE, NOT_FOUND, RANGE, CASH, FULL,
ALREADY_BOOKED, EMPTY, NO_HISTORY and CAPACITY.
