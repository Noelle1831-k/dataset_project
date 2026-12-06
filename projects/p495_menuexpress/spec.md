# MenuExpress — line protocol specification

Reads whitespace-separated commands from stdin, one command per line. Blank
lines are ignored. `QUIT` or EOF terminates with exit code 0. Every failure
prints a single `ERR <CODE>` line on stdout and never changes state.

Tokens are separated by spaces, tabs or carriage returns. Integers are
`-?[0-9]+` with at most 10 digits and must fit a signed 32-bit range.
Identifiers (`id`) are 1..12 chars of `[A-Za-z0-9_]`; names are 1..16 chars of
`[A-Za-z0-9_-]`; tags are 1..10 chars of `[a-z0-9_]`. Nothing is quoted, so a
name can never contain a space.

## Commands

`ADD_RESTAURANT <rid> <name> <eta_ms>` — register a restaurant. `eta_ms` is
0..86400000. Duplicate rid ⇒ `ERR DUP_RESTAURANT`, more than 48 restaurants ⇒
`ERR CAPACITY`. Prints `OK RESTAURANT <rid> <restaurant_count>`.

`ADD_DISH <rid> <did> <name> <price> <prep_ms> <calories> <tag>` — register a
dish on an existing restaurant. `price` 1..1000000 cents, `prep_ms`
0..14400000, `calories` 0..5000. Missing restaurant ⇒ `ERR NO_RESTAURANT`,
duplicate dish ⇒ `ERR DUP_DISH`, more than 128 dishes ⇒ `ERR CAPACITY`.
Prints `OK DISH <did> <rid> <dish_count_of_that_restaurant>`.

`MENU_ADD <mid> <rid> <did> <qty>` — append `qty` (1..99) portions of a dish
to a personal menu. The menu is created on first use for that rid; reusing a
mid with another rid ⇒ `ERR MENU_CONFLICT`. A dish must belong to the given
restaurant ⇒ `ERR DISH_MISMATCH`. Adding to an existing line accumulates and
clamps at 99. Prints `OK MENU <mid> <did> <resulting_qty> <line_count>`.

`MENU_DROP <mid> <did>` — remove a line. Missing menu ⇒ `ERR NO_MENU`, missing
line ⇒ `ERR NO_LINE`. Prints `OK DROP <mid> <did> <line_count>`.

`MENU_SHOW <mid>` — print one `ITEM` line per portion row sorted by unit price
descending then dish id ascending, followed by `TOTAL`:

    ITEM <did> <name> <qty> <unit_price> <line_total>
    TOTAL <mid> <rid> <line_count> <item_count> <subtotal>

`SCHEDULE <mid> <delivery|pickup> <slot_ms>` — price and time the order.
`slot_ms` is 0..604800000. Empty menu ⇒ `ERR EMPTY_MENU`, unknown mode ⇒
`ERR BAD_MODE`. Integer arithmetic only:

    fee       = pickup ? 0 : min(900, 300 + subtotal * 5 / 100)
    tax       = subtotal * 875 / 10000
    total     = subtotal + fee + tax
    prep      = restaurant_eta + max(prep_ms) + (delivery ? 600 : 0)
    ready_at  = slot_ms + prep

Prints `OK SCHEDULE <mid> <mode> <slot> <fee> <tax> <total> <prep> <ready>` and
replaces the menu's previous schedule.

`RANK <k> <tag>` — rank restaurants owning at least one dish with the tag. With
`n` matching dishes, summed price `sp`, summed calories `tc` and minimum prep
`mn`:

    score     = (sp * 100) / n + tc / n - mn / 10
    avg_price = sp / n

Every division is floor division on non-negative integers. Rows are ordered by
score descending, then `n` descending, then rid ascending, truncated to `k`
(1..50). Prints one `RANK <position> <rid> <score> <n> <avg_price>` per row,
positions starting at 1. No candidate ⇒ `ERR NO_MATCH`.

`STATS` — three fixed lines:

    STATS <restaurants> <dishes> <menus> <lines> <items> <subtotal>
    TOP <rid> <dish_count>
    TAG <tag> <dish_count> <avg_price>

`TOP` is the restaurant with most dishes (tie: rid ascending) or `TOP - 0`.
`TAG` is the most frequent dish tag (tie: tag ascending) with the floor average
price of its dishes, or `TAG - 0 0`.

`UNDO` — restore the whole store to the snapshot taken before the last state
changing command (`ADD_RESTAURANT`, `ADD_DISH`, `MENU_ADD`, `MENU_DROP`,
`SCHEDULE`). At most 40 snapshots are retained (oldest dropped first).
Prints `OK UNDO <snapshots_left>`, or `ERR NO_UNDO` when empty. Queries never
push snapshots.
