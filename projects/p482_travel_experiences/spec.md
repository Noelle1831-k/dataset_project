# Travel Experiences CLI

Line protocol over stdin/stdout. Blank lines ignored. EOF or `QUIT` exits 0.
All numbers are non-negative integers; all sorting is deterministic.

## Commands

- `ADD <id> <name> <category> <locality> <duration> <cost> <seats> <rating>`
- `UPD <id> <field> <value>` fields: name, category, locality, duration, cost, seats, rating
- `DEL <id>` (fails with `ERR STATE` while active bookings exist)
- `BOOK <id> <qty>` -> booking id `B<n>`; cost = qty * current cost
- `CANCEL <booking_id>`
- `REVIEW <id> <rating_bp>` (0..10000, integer running mean)
- `PREF <category> <weight_bp>` (0..10000)
- `FIND <category|ALL> <max_cost> <min_rating> <limit>`
- `REC <category|ALL> <k>` (available experiences only, score = rating*(10000+weight)/10000)
- `STATS`
- `UNDO`

Categories: adventure, culture, cuisine, wellness, nature.
Tokens: 1..24 chars, alphanumeric plus `_` and `-`.
Ranges: duration 1..100000, cost 0..100000000, seats 0..100000, rating 0..10000,
weight 0..10000, qty 1..100000, limit 0..50, k 1..50.

## Output

- `OK ADD <id>`, `OK UPD <id> <field>`, `OK DEL <id>`
- `OK BOOK <bid> <id> <qty> <cost>`
- `OK CANCEL <bid>`, `OK REVIEW <id> <rating> <reviews>`
- `OK PREF <category> <weight>`, `OK UNDO <kind>`
- `FIND`: `COUNT <n>` then `EXP <id> <name> <cat> <loc> <dur> <cost> <rating> <seats>`
- `REC`: `RCOUNT <n>` then `RANK <pos> <id> <score>`
- `STATS`: `STATS n=<n> seats=<s> booked=<b> revenue=<r> mean_cost=<m> median_cost=<d> util_bp=<u> avg_rating=<a> top=<cat>`
- Errors: `ERR PARSE|ARGS|EXISTS|NOTFOUND|STATE|FULL|EMPTY`

FIND order: rating desc, cost asc, id asc. REC order: score desc, id asc.
