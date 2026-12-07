# Inventory Trading Board (Model-B)

A deterministic stdin -> stdout trading board for role-playing game players.
Players register, advertise items, buy from each other, cancel listings,
search the board, rate trading partners, and roll the journal back.
All money is integer cents; all ratings use integer basis points.
Every error is reported as `ERR <CODE> ...` with exit code 0.

## Protocol

One command per line. Blank lines are ignored. Tokens are separated by whitespace.
Commands are matched case-insensitively; identifiers are case-sensitive ASCII
words of 1..15 characters from `[A-Za-z0-9_-]`. An `EXIT` or `QUIT` line, or
end of input, terminates the process with status 0.

## Commands

### REGISTER <player> <flair>
Creates a trader with an opening balance of 100000 cents.
`OK REGISTER pid=<player> flair=<flair> balance=100000`
Errors: `ERR SYNTAX args`, `ERR BAD_ARG pid|flair`, `ERR DUP_PLAYER <player>`.

### POST <lid> <seller> <item> <cat> <qty> <price>
Advertises `qty` units at `price` cents per unit. `qty` is 1..1000,
`price` is 1..100000000.
`OK POST lid=<lid> seller=<seller> item=<item> cat=<cat> qty=<qty> price=<price>`
Errors: `ERR SYNTAX args`, `ERR BAD_ARG lid|seller|item|cat|qty|price`,
`ERR NO_PLAYER <seller>`, `ERR DUP_LISTING <lid>`.

### BUY <lid> <buyer> <qty>
Purchases up to the remaining quantity. Cost is `qty * price`; the board fee
is `cost * 250 // 10000` and the seller receives `cost - fee`.
`OK TRADE lid=<lid> qty=<qty> cost=<cost> fee=<fee> net=<net> buyer_balance=<b> left=<left>`
Errors: `ERR SYNTAX args`, `ERR NO_LISTING <lid>`, `ERR NO_PLAYER <buyer>`,
`ERR SELF_TRADE <lid>`, `ERR QTY_SHORT avail=<n>`, `ERR FUNDS need=<c> have=<b>`.
A listing whose remaining quantity reaches zero leaves the board.

### REMOVE <lid> <seller>
Withdraws the caller's own listing.
`OK REMOVE lid=<lid> qty=<qty>`
Errors: `ERR NO_LISTING <lid>`, `ERR NOT_OWNER <lid>`.

### FILTER <cat> <max_price> [limit]
Predicate search over active listings. `cat=*` matches every category; otherwise
the category must match exactly. `max_price` is inclusive (0..100000000);
`limit` defaults to 5 and must be 1..50.
Results sort by price ascending, then seller mean rating descending, then lid
ascending. The header reports both emitted and matched counts.
`OK FILTER count=<emitted> total=<matched>`
`ROW lid=<lid> item=<item> seller=<seller> price=<p> qty=<q> rating=<bps>`
Errors: `ERR SYNTAX args`, `ERR BAD_ARG cat|price|limit`.

### RATE <player> <score>
Adds one integer score in 1..5; the mean is reported in basis points, floored.
`OK RATE pid=<player> score=<score> count=<n> mean_bps=<m>`
Errors: `ERR BAD_ARG score`, `ERR NO_PLAYER <player>`.

### ROLLBACK <steps>
Restores the state from `steps` mutations ago and truncates the journal.
The journal keeps at most 256 pre-mutation snapshots; the oldest is dropped
when the journal is full. `steps` must be 1..100000.
`OK ROLLBACK applied=<steps> depth=<remaining>`
Errors: `ERR BAD_ARG steps`, `ERR EMPTY depth=<d>` when the requested depth
exceeds stored history.

## Other errors
`ERR UNKNOWN_CMD <CMD>` for an unrecognised verb.
Any malformed numeric literal, out-of-range value, or wrong arity never
crashes the engine; it yields an error line and processing continues.
