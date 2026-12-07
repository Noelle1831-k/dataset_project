# MenuExpress — Model-B CLI Specification

MenuExpress is a deterministic stdin/stdout line-protocol engine for personalized
restaurant menus. Every value is an exact integer; money is integer cents.

## Protocol

- One command per line, whitespace-separated `KEY=value` tokens. Blank lines are ignored.
- Commands are case-insensitive; keys are case-insensitive; values are case-sensitive.
- `EXIT` or `QUIT` terminates with status 0; end-of-file also terminates with status 0.
- Invalid input prints one `ERR <CODE>` line and does not terminate the process.
- Error codes: `SYNTAX` (malformed line/duplicate key), `ARG` (unknown/missing key or
  bad value/bounds), `UNKNOWN` (command), `CONFLICT` (duplicate id), `NOT_FOUND`
  (missing entity), `MIN_ORDER` (basket below restaurant minimum), `STATE`
  (illegal status transition), `EMPTY` (nothing to roll back).

## Commands

### REGISTER r=<id> name=<word> fee=<cents> min=<cents> eta=<minutes>
Create a restaurant. `fee` 0..100000, `min` 0..100000, `eta` 1..240.
Output `OK REGISTER r=<id> fee_cents=<fee> min_cents=<min> eta_min=<eta>`.

### ADD_DISH r=<id> d=<id> name=<word> price=<cents> prep=<minutes>
Add a dish to a registered restaurant. `price` 1..100000, `prep` 0..120.
Output `OK ADD_DISH r=<id> d=<id> price_cents=<price> prep_min=<prep> dish_count=<n>`.

### BUILD m=<id> r=<id> dishes=<id,id,...> mode=<delivery|pickup>
Create a DRAFT personalized menu from 1..8 distinct dishes of one restaurant.
Subtotal is the sum of prices; delivery adds the restaurant fee (pickup has zero fee).
`total = subtotal + fee`. ETA is restaurant base ETA plus the maximum prep time,
plus 10 minutes for delivery. The basket must meet the restaurant minimum.
Output `OK BUILD m=<id> subtotal_cents=<s> fee_cents=<f> total_cents=<t> eta_min=<e> status=DRAFT`.

### UPDATE m=<id> status=<SCHEDULED|CONFIRMED|CANCELLED> [slot=<minutes>]
Legal transitions: DRAFT→SCHEDULED, SCHEDULED→CONFIRMED, DRAFT/SCHEDULED/CONFIRMED→
CANCELLED. SCHEDULED requires `slot` in 0..1440. Other targets must omit `slot`.
Output `OK UPDATE m=<id> status=<status> slot=<slot-or--1> eta_min=<e> total_cents=<t>`.

### SEARCH [r=<id>] [mode=...] [status=...] [min_total=<cents>] [max_total=<cents>]
###        [sort=<total|eta|id>] [limit=<1..50>]
Filter menus by inclusive predicates, sort ascending with menu id as the final
tie-breaker, then take the first `limit` rows (default 20). Output an `OK SEARCH`
summary followed by one `ROW` line per selected menu.

### REPORT
Output global counts, confirmed revenue, integer mean/median confirmed total,
nearest-rank p90 ETA, and the top confirmed-revenue restaurant (id tie-break).

### ROLLBACK n=<steps>
Undo up to `n` (1..1000) most recent state-changing transactions in LIFO order.
Output `OK ROLLBACK applied=<count> seq=<transaction-sequence>`.
