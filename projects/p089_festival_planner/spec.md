# Festival Planner — Deterministic CLI Simulation

Pure stdin -> stdout line protocol. EOF or `QUIT` exits with code 0. Blank lines are ignored.
All money amounts are integers: fees and budget in dollars, ticket price and revenue in cents.
Invalid input prints one `ERR <CODE>` line on stdout and keeps the process alive (exit 0).

## State model

- `budget` dollars, `price_cents`, `reputation` (0..100, starts 50), `day` (starts 0)
- `tickets` and `revenue_cents` accumulate over simulated days
- at most 12 booked artists, one artist per slot (`slot` 1..12)
- a booking is `id genre fee draw slot`; `value = draw * 1000 // fee` (floor, fee >= 1)
- `spent` tracks net fees paid (refunds reduce it)

## Commands

1. `INIT <budget>` — reset festival, clear history. `OK init budget=<b>`
2. `BOOK <id> <genre> <fee> <draw> <slot>` — insert or update a booking.
   `OK book <id> slot=<s> fee=<f>` / `OK update <id> slot=<s> fee=<f>`
3. `CANCEL <id>` — refund 90% of the fee (floor). `OK cancel <id> refund=<r>`
4. `PRICE <cents>` — set ticket price, 0..100000. `OK price <cents>`
5. `STEP <days>` — simulate 1..30 days, printing one `DAY ...` line per day and one
   `STEP days=<n> tickets=<sum> revenue_cents=<sum> rep=<r> day=<d>` summary line.
6. `UNDO` — restore the snapshot before the last mutating command. `OK undo day=<d> bookings=<n>`
7. `LIST [genre]` — list bookings by slot; optional exact genre filter. `LIST <count>` + rows
8. `TOP <k>` — rank bookings by value desc, draw desc, id asc. `TOP <m>` + ranked rows
9. `STATS` — aggregate report (counts, sums, integer average/median, min/max draw, genres)
10. `STATE` — one-line state dump.

## Simulation formulas (integer only, floor division on non-negative values)

For day `d` (1-based, `d = day + 1`):

- weather by `d % 5`: sunny 12000bp, clear 10800, rain 8500, storm 7000, heat 9500
- competition: `6000` bp when `d % 7 == 3`, otherwise `10000` bp
- demand: `price <= 6000` -> `min(13000, 10000 + (6000 - price) // 6)`,
  else `max(2500, 10000 - (price - 6000) // 3)`
- reputation factor: `7000 + reputation * 60`
- `draw_sum` = sum of booked draws
- `att = draw_sum * weather // 10000`, then multiply by demand, reputation and
  competition basis points, each followed by `// 10000`; cap at 20000 per day
- revenue for the day = `att * price_cents` cents; budget gains `revenue // 100` dollars
- reputation delta: `+3` if crowd ratio >= 8500bp, `+1` if >= 5000bp, `-2` if < 1500bp;
  `-2` if price > 12000, `+1` if price < 2000; `-1` in storm; `-2` when the lineup is
  empty; reputation is clamped to 0..100.

## Error codes

`E_CMD` unknown command, `E_ARGS` bad arity/type/genre/token, `E_STATE` no INIT yet,
`E_NOID` unknown artist id, `E_SLOT` slot outside 1..12 or occupied,
`E_BUDGET` insufficient budget, `E_UNDO` empty history, `E_PRICE` bad price,
`E_DAYS` days outside 1..30, `E_LIMIT` slot table full.

Negative numbers are parsed explicitly (sign + digits) and rejected when out of int32 range.
