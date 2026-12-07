# CuisineConnect — line protocol specification

A headless engine for local restaurant menus, collaborative meal customization,
pickup/delivery slot scheduling and deterministic revenue reporting.
Pure stdin -> stdout, one command per line, blank lines ignored, `QUIT` or EOF exits 0.

## Tokenizer
Whitespace splits tokens. Every numeric token must be an optional leading `-`
followed by at least one ASCII digit; anything else is a syntax error.
Anything after `QUIT` is ignored.

## Entities
* Restaurant: `id` (1..9999), `name` (single token, 1..24 chars), `capacity` (1..200 seats/slot), `prep` (0..600 min).
* Dish: `id` (1..99999), `rid`, `name` token, `price` cents (1..100000), `prep` (1..240), `diet` in {VEG,VEGAN,GF,HALAL,NONE}.
* Order: `oid` (1..999999), `rid`, `slot` (-1 while unscheduled), `mode` in {DELIVERY,PICKUP},
  lines of `dish_id:qty` (qty 1..50, distinct dish ids, 1..5 lines), `customs` (<=3 codes), `status`.

## Commands
```
RESTAURANT <id> <name> <capacity> <prep>      -> OK RESTAURANT <id>
DISH <id> <rid> <name> <price> <prep> <diet>  -> OK DISH <id>
ORDER <oid> <rid> <slot> <mode> <n> <dish:qty>...  -> OK ORDER <oid>
CUSTOM <oid> <code>                           -> OK CUSTOM <oid> <code>
SCHEDULE <oid> <slot>                         -> OK SCHEDULE <oid> <slot>
DEL <oid>                                     -> OK DEL <oid>
UNDO                                          -> OK UNDO <kind> <id>
MENU <rid>                                    -> OK MENU <rid> <count> + DISH lines
ORDERS <rid> <status|ALL>                     -> OK ORDERS <rid> <count> + ORDER lines
RANK <rid> <k>                                -> OK RANK <rid> <count> + RANK lines
STATS [<rid>]                                 -> OK STATS ... one line
QUIT
```

`slot` for ORDER may be `-1` (unscheduled) or a multiple of 15 in `[0,1425]`.
`ORDER` with a concrete slot performs the same capacity check as `SCHEDULE`.

## Arithmetic (exact integers only)
Customization table (cents per unit, prep minutes):
`EXTRA +120/+4`, `LESS -80/-2`, `SPICY +60/+1`, `NOSALT 0/0`.

```
units    = sum(qty)
base     = sum(price * qty)
adj      = sum(code_cents) * units        # per-unit surcharge
subtotal = max(0, base + adj)
fee      = 0 if mode == PICKUP else (subtotal * 15) / 100   # floor
total    = subtotal + fee
prep     = max(dish prep) + sum(code_prep); if prep < 5 then 5
```
Revenue, average and median use non-negative floor division only.
Median of an even-sized multiset is `(a + b) / 2`.

## Status machine
`NEW` -> `CUSTOMIZED` (first CUSTOM stays CUSTOMIZED) -> `SCHEDULED` (SCHEDULE),
`DEL` sets `CANCELED` (row is retained, capacity is released, revenue excluded).
CANCELLED orders reject CUSTOM and SCHEDULE with `ERR STATE`.

## Ordering / tie-breaks
* `MENU`: dish id ascending.
* `ORDERS`: slot ascending with unscheduled (`-1`) last, then order id ascending.
* `RANK`: revenue descending, then units descending, then dish id ascending.
* `STATS` peak slot: highest active order count, ties resolved by smaller slot.

## Error codes (always stdout `ERR <CODE>`, exit code 0)
`ERR SYNTAX` malformed token/arity, `ERR ARG` out-of-range number/enum,
`ERR DUP` duplicate id or repeated custom code, `ERR NOTFOUND` unknown id,
`ERR CAPACITY` slot full, `ERR LIMIT` too many lines/customs, `ERR STATE`
illegal transition, `ERR EMPTY` undo on empty history, `ERR UNKNOWN` bad verb.
