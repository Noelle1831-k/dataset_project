# Doodle Designer Model-B CLI

Pure stdin to stdout. Blank lines are ignored. `EXIT` or `QUIT` stops with status 0.
All command names are case-insensitive; keys and values are lower-case ASCII tokens.
Every invalid command prints one `ERR <CODE>` line and leaves state unchanged.

## Commands

- `CREATE id=<id> w=<1..256> h=<1..256>` creates a layer. IDs are 1-12 letters, digits or `_`; duplicates fail. `z` is auto-assigned as the highest existing z plus one.
- `STROKE id=<id> x=<0..w-1> y=<0..h-1> size=<1..31> opacity=<0..100>` paints a clipped square brush. Ink added is `area * opacity // 100`; the stroke count always advances.
- `ERASE id=<id> x=<0..w-1> y=<0..h-1> size=<1..31>` clears up to `area` ink units, clamped at zero.
- `REORDER id=<id> z=<0..9999>` changes the layer depth key.
- `FILTER [id=<id>] [min=<n>] [max=<n>] [z=<n>] [sort=id|z|coverage] [order=asc|desc] [limit=<1..50>]` selects layers; no match prints `EMPTY`.
- `REPORT [top=<1..10>]` prints STATS plus that many leaderboard rows.
- `ROLLBACK steps=<1..64>` undoes that many recorded mutations and prints the actual count. Empty history prints `ERR EMPTY`.

## Canonical output

`OK CREATE id=<id> z=<z>`
`OK STROKE id=<id> coverage=<n>`
`OK ERASE id=<id> coverage=<n>`
`OK REORDER id=<id> z=<z>`
`LAYER id=<id> width=<w> height=<h> z=<z> strokes=<n> erases=<n> coverage=<n> status=active`
`MATCH id=<id> coverage=<n> z=<z>`
`STATS layers=<n> strokes=<n> erases=<n> coverage=<n> mean=<n> median=<n> max=<n>`
`TOP <rank> id=<id> coverage=<n> z=<z>`
`OK ROLLBACK steps=<actual> layers=<n>`

## Errors

`SYNTAX` malformed tokens/keys, `ARG` missing or out-of-range typed values, `NOT_FOUND` unknown layer,
`DUPLICATE` repeated create, `EMPTY` rollback with no history. Ties sort by z then id ascending; primary
sort order is the only reversed key. Integer arithmetic is exact and non-negative.
