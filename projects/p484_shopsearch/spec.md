# ShopSearch — Line Protocol Specification

All amounts are integer cents, ratings are basis points (`0..10000`, i.e. 4.35 stars = 4350).
Input is read line by line from stdin; blank lines are ignored. `QUIT` or EOF exits with code 0.
Every successful command prints `OK ...` or a result block; every failure prints `ERR <CODE>`.
No failure ever changes state or terminates the process early.

## Entities
A product has: `id` (token), `name` (token), `category` (token), `price` (base price, cents),
`rating` (basis points), `stock` (integer units), `reviews` (count), `review_sum` (sum of stars 1..5),
and `offers` (map retailer token -> integer cents).

- `best_price` = minimum of the base price and every offer price.
- `review_avg_bp` = `review_sum * 10000 // (reviews * 5)` when `reviews > 0`, else `0`.
- `effective_rating_bp` = `rating` when `reviews == 0`, else `(rating + review_avg_bp) // 2`.

## Commands

### ADD id name category price rating stock
Creates a product. `price` 0..100000000, `rating` 0..10000, `stock` 0..1000000.
- `OK ADD <id>` / `ERR ARGS` / `ERR PARSE` / `ERR DUP` / `ERR RANGE`

### REVIEW id stars
Adds one customer review. `stars` 1..5.
- `OK REVIEW <id> <reviews> <review_avg_bp>` / `ERR NOTFOUND` / `ERR PARSE` / `ERR RANGE`

### OFFER id retailer price
Records the price of the same product at another retailer (`RET` = base retailer is implicit).
`price` 0..100000000. Re-offering the same retailer replaces its price.
- `OK OFFER <id> <retailer> <best_price> <spread>` where `spread = best_price` max minus min over
  base + all offers / `ERR NOTFOUND` / `ERR RANGE` / `ERR PARSE`

### UPDATE id field value
`field` is one of `price`, `rating`, `stock`, `category`, `name`.
Each value is validated with the same ranges as `ADD`.
- `OK UPDATE <id> <field> <value>` / `ERR NOTFOUND` / `ERR ARGS` / `ERR FIELD` / `ERR PARSE` / `ERR RANGE`

### DEL id
Removes the product (and its offers).
- `OK DEL <id>` / `ERR NOTFOUND` / `ERR ARGS`

### UNDO
Reverts the most recent state-changing command (`ADD`, `REVIEW`, `OFFER`, `UPDATE`, `DEL`).
A deleted product is restored with all of its offers and review counters.
- `OK UNDO <action> <id>` / `ERR EMPTY`

### SEARCH keyword
Case-insensitive substring match on `name`; only products with `stock > 0`.
Result block sorted by `effective_rating_bp` desc, then `best_price` asc, then `id` asc.
```
RESULT <n>
<id> <name> <category> <best_price> <effective_rating_bp>
```

### FILTER category min_price max_price min_rating
`category` is a token or `*` for every category. Inclusive bounds on `best_price`, inclusive
lower bound on `effective_rating_bp`; only products with `stock > 0`.
Sort by `best_price` asc, then `effective_rating_bp` desc, then `id` asc.
```
RESULT <n>
<id> <best_price> <effective_rating_bp> <category>
```

### TOP k category
Top `k` (`1..100`) products of the category (`*` = all) with `stock > 0`, by composite score:
`score = eff_rating*4 + review_avg_bp*3 + min(2000, reviews*20) + max(0, 1000 - best_price//50)`.
Sort by score desc, then `reviews` desc, then `best_price` asc, then `id` asc.
```
RESULT <n>
<rank> <id> <score>
```

### STATS category
Aggregate over `stock > 0` products of the category (`*` = all), sorted price list for the median.
`median` is the lower median (index `(n-1)//2`) of `best_price`. `avg` is `sum // n`.
```
STATS <n> <min_price> <max_price> <avg_price> <median_price> <avg_rating> <total_offers>
```
When `n == 0`: `STATS 0 0 0 0 0 0 0`.

### OFFERS id
Lists the base retailer plus all offers, sorted by price asc then retailer asc.
Base retailer is the literal token `RET`.
```
RESULT <n>
<retailer> <price>
```

### Error codes
`ERR ARGS` wrong argument count, `ERR PARSE` non-integer or empty token, `ERR RANGE` value out of
allowed range, `ERR DUP` duplicate id, `ERR NOTFOUND` unknown id, `ERR FIELD` unknown update field,
`ERR EMPTY` nothing to undo, `ERR CMD` unknown command.

## Worked example
```
ADD p1 Lamp Home 2500 4400 5
REVIEW p1 5
OFFER p1 BobMart 2199
TOP 1 *
STATS *
```
```
OK ADD p1
OK REVIEW p1 1 10000
OK OFFER p1 2199 301
RESULT 1
1 p1 59777
STATS 1 2199 2199 2199 2199 7200 1
```
