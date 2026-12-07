# Price Comparison Assistant — CLI Specification

Line protocol on stdin, one command per line, EOF or `QUIT` exits 0. Blank lines ignored.
All money is integer **cents**. All ratios are basis points (0..10000), integer.

## Model
A *offer* belongs to a product and a retailer:

    id (string, unique, <=32 chars, alnum/underscore/dash)
    product (string, <=32 chars)
    retailer (string, <=32 chars)
    base_cents (int, 1..99999999)
    shipping_cents (int, 0..9999999)
    coupon_bp (int, 0..9000)          # percent off the item subtotal, in basis points
    stock (int, 0..100000)
    rating (int, 0..500)              # 0..5.00 stars scaled by 100

Effective price (integer, deterministic):

    discounted = base_cents - (base_cents * coupon_bp) // 10000
    total = discounted + shipping_cents

Only offers with `stock > 0` are *buyable*.

## Commands

### ADD <id> <product> <retailer> <base> <ship> <coupon_bp> <stock> <rating>
Create an offer. Errors: `ERR DUP_ID`, `ERR BAD_ARG`.

### OFFER <id> <field> <value>
Fields: `base`, `ship`, `coupon`, `stock`, `rating`. Errors: `ERR NO_ID`, `ERR BAD_FIELD`, `ERR BAD_ARG`.

### UPDATE <id> <base> <ship> <coupon_bp> <stock> <rating>
Bulk replace the five numeric fields. Records history. Errors: `ERR NO_ID`, `ERR BAD_ARG`.

### DELETE <id>
Remove an offer, recording it for undo. Errors: `ERR NO_ID`.

### QUERY <product> [<max_total>] [<min_rating>] [<retailer>]
Filters buyable offers of that exact product by optional total ceiling (inclusive),
minimum rating (inclusive), and exact retailer. Emits one `OFFER` line per row sorted by
total asc, then rating desc, then id asc, followed by `COUNT <n>`.
Unknown product with no rows yields only `COUNT 0`.

### TOP <product> <k>
Top-K buyable offers, same ordering as QUERY, prefixed `RANK <pos> ...`, then `COUNT <n>`.
`ERR BAD_ARG` when k<1 or k>100.

### STATS <product>
Reports `COUNT`, `BUYABLE`, `MIN`, `MAX`, `MEDIAN`, `MEAN` (integer floor over buyable
totals, `MEAN 0` when none), `OUTLIERS` (totals strictly above `mean + 2*spread` where
spread is the mean absolute deviation, `0` when none), `TOP_RETAILER` (retailer with most
buyable offers; ties by lexicographic name; `-` when none).

### UNDO [<n>]
Roll back the last n state-changing operations (ADD/OFFER/UPDATE/DELETE), default 1.
n must be 1..1000. Emits `UNDONE <applied>` then `SIZE <offers>`.
`ERR BAD_ARG` on bad n; `UNDONE 0` when nothing to undo.

## Error contract
Any invalid command prints exactly one `ERR <CODE>` line on stdout and continues.
Codes: `BAD_CMD`, `BAD_ARG`, `DUP_ID`, `NO_ID`, `BAD_FIELD`, `TOO_MANY`.
Never crash; exit code always 0 on normal termination.
