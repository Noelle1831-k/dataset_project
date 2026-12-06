# Inventory Trading Board

A deterministic stdin-to-stdout marketplace engine for role-playing game item trading.
Every command emits one or more result lines. Invalid input emits `ERR <CODE>` and never
changes game state. EOF or `QUIT` exits with status 0; blank lines are ignored.

## State

- Players have gold, revenue, spent, completed trades, rating sum, and rating count.
- Listings have a unique item id, owner, name, category, unit price, and quantity.
- New players receive the starting gold configured by `INIT` (default 1000).
- Successful `ADD`, `UPDATE`, `DEL`, `BUY`, and `RATE` operations are undoable.

## Commands

- `INIT <gold>` resets all state and history. Gold is 0..1000000000.
- `ADD <item> <owner> <name> <price> <qty> <category>` creates a listing.
- `UPDATE <item> <price> <qty>` changes price and quantity.
- `DEL <item>` removes a listing.
- `BUY <item> <buyer> <qty>` transfers quantity and gold, recording a trade.
- `RATE <player> <score>` records an integer score from 1..5.
- `SEARCH <keyword> <max_price>` lists active items matching name/category and price.
- `RANK <k>` lists paying sellers by revenue, average rating, trades, then player id.
- `STATS` prints marketplace aggregates using integer floor averages.
- `UNDO <n>` rolls back the latest n successful mutations.
- `QUIT` exits.

## Exact Output Forms

- `OK INIT <gold>`
- `OK ADD <item>`
- `OK UPDATE <item>`
- `OK DEL <item>`
- `OK BUY <item> <qty> <total> <buyer_gold>`
- `OK RATE <player> <avg_x100>`
- `RESULT <count>` followed by `<item> <owner> <price> <qty> <name> <category>`
- `RANK <count>` followed by `<position> <player> <revenue> <trades> <avg_x100>`
- `STATS listings=<n> qty=<n> value=<n> avg_price=<n> median_price=<n> sellers=<n> trades=<n> volume=<n> players=<n>`
- `OK UNDO <n>`

Average ratings are stored as integer hundredths (`sum*100/count`). The statistics
median uses the lower middle element for an even number of active listings. Search
is ASCII case-insensitive and sorts by price ascending then item id ascending.

## Error Codes

`ERR COMMAND`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR QTY`, `ERR SELF`,
`ERR GOLD`, `ERR RANGE`.
