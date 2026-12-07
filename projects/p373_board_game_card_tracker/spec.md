# Board Game Card Tracker

A deterministic stdin/stdout line-protocol ledger for board-game card collections.
Blank lines are ignored. `QUIT` or end-of-file exits with status 0. Invalid input
prints one `ERR <CODE>` line and leaves state unchanged; the session continues.

## Data model

A card has an integer id (1..9999), an uppercase name (1..18 identifier chars),
a quantity (0..99), a condition, a folder, and up to three tags. At most 64
distinct cards are stored. Identifiers use ASCII letters, digits, and `_`.

Conditions and integer scores:
`POOR=10`, `PLAYED=25`, `GOOD=40`, `EXCELLENT=60`, `NEAR_MINT=80`, `MINT=100`.
A card's collection value is `quantity * condition score`.

## Commands

- `ADD <id> <name> <qty> <condition> <folder> <tags>`
  Adds a new card. Tags are `-` for none or comma-separated tags. On success:
  `OK ADD <id> <value>`.
- `UPDATE <id> <field> <value>`
  Fields: `QTY` (0..99), `COND` (condition), `FOLDER`, `NAME`, and `TAG`.
  A tag value is `+TAG` to add or `-TAG` to remove. Success: `OK UPDATE <id>`.
- `REMOVE <id>` removes a card. Success: `OK REMOVE <id>`.
- `SEARCH <folder|*> <tag|*> <min_condition|*> <min_qty>`
  Prints `RESULT <count>` and matching cards in ascending id order:
  `CARD <id> <name> <qty> <condition> <folder> <tags> <value>`.
  `*` is a wildcard; a condition filter is inclusive; tags are case-normalized.
- `RANK <k> <key>` ranks at most `k` cards, where key is `VALUE`, `QTY`, `COND`,
  or `NAME`. Prints `RANK <count>` and `<position> <id> <name> <metric>`.
  Numeric keys sort descending, names ascending, with deterministic tie-breaks.
  `k` is 1..64; if fewer cards exist, all cards are listed.
- `STATS` prints one aggregate line followed by one condition-count line:
  `STATS cards=<n> qty=<n> value=<n> available=<n> avg_value=<n> median_qty=<n> top_folder=<folder>:<qty> tags=<n> undo=<n>`
  `COND POOR=<n> PLAYED=<n> GOOD=<n> EXCELLENT=<n> NEAR_MINT=<n> MINT=<n>`
  Available means quantity >= 2. Average and median use non-negative integer floor.
- `UNDO` rolls back the most recent successful mutation and prints
  `UNDO <ADD|UPDATE|REMOVE> <id>`. With no history: `ERR EMPTY`.

## Error codes

`SYNTAX` malformed command or wrong argument count, `ARG` invalid token/range,
`DOMAIN` unknown condition or ranking key, `DUPLICATE` duplicate id/tag,
`NOTFOUND` missing card/tag, `CAPACITY` card limit, `LIMIT` tag limit,
`EMPTY` empty undo history. History retains at most 128 entries.
