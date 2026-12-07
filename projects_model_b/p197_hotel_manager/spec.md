# Hotel Manager — Model-B CLI Specification

## Purpose
A deterministic, turn-based hotel operations engine. Guests are booked into typed
rooms; advancing days earns nightly revenue while staffing pressure changes the
hotel rating. Every mutating command is journaled for exact rollback.

## Line protocol
- Read UTF-8 lines from stdin, write one response line per command to stdout.
- Blank lines are ignored. EOF, `EXIT`, and `QUIT` terminate with exit code 0.
- Commands are case-insensitive; keys are lower-case and values have no spaces.
- Every argument token is `key=value`. Unknown, duplicate, or missing keys yield
  `ERR BAD_ARG`. All errors keep the process alive and exit code 0.

## Commands
| Command | Form | Success output |
|---|---|---|
| INIT | `INIT cash=<int> rooms=<int> staff=<int>` | `OK hotel=open cash=... rooms=... staff=...` |
| BOOK | `BOOK id=<id> type=<kind> nights=<n> guests=<g> rate=<r>` | `OK booking=... type=... nights=... guests=... rate=...` |
| MODIFY | `MODIFY id=<id> nights=<n> guests=<g> rate=<r>` | `OK booking=... nights=... guests=... rate=...` |
| CANCEL | `CANCEL id=<id>` | `OK booking=... fee=...` |
| STEP | `STEP days=<n>` | `OK day=... revenue=... completed=... rating=...` |
| ROLLBACK | `ROLLBACK steps=<n>` | `OK day=... active=... journal=...` |
| REPORT | `REPORT` | `REPORT cash=... day=... ...` |

## Domain constants
- Room inventory from total rooms: standard `rooms//2`, deluxe `rooms//3`,
  suite the remainder.
- Guest capacity: standard 2, deluxe 3, suite 4.
- Booking limits: id 1–15 chars `[A-Za-z0-9_-]`, nights 1–30, guests 1–capacity,
  rate 1–1,000,000. INIT: cash 0–1,000,000,000, rooms 1–500, staff 1–200.
- Status: active, completed, cancelled. Room allocation counts active bookings.
- Duplicate booking ids are rejected even after completion or cancellation.

## Step semantics
For each simulated day, in booking-id creation order:
1. Add `rate` to cash and revenue; decrement remaining nights; finish at zero.
2. Compute active guest load. If zero, rating is unchanged; if load <= staff*8,
   rating rises by 20; otherwise it falls by
   `min(500, (load - staff*8) * 100 // (staff*8))`.
3. Increment day. Rating is clamped to 0..10000.

Cancellation refunds no cash but charges `rate * remaining // 4` as revenue and
lowers rating by 200. MODIFY preserves nights already consumed:
`remaining = new_nights - (old_nights - old_remaining)` and requires a positive
remaining term.

## Report
`REPORT` emits one canonical line, fields in this order:
`cash`, `day`, `rating`, `active`, `completed`, `cancelled`, `revenue`,
`occupancy_bp` (active rooms / total rooms * 10000, floor), `mean_rate`,
`median_rate`, and `top` (highest active rate, id ascending tie-break, or `none`).

## Journal
A pre-mutation snapshot is stored for BOOK, MODIFY, CANCEL, and STEP. The
journal holds at most 64 snapshots; the oldest are discarded when full. INIT
clears history. ROLLBACK reports `ERR EMPTY` when too many steps are requested.

## Error codes
`ERR BAD_ARG`, `ERR EMPTY`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR FULL`.
