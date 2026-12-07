# Music Chord Finder (Model-B)

A stdin/stdout symbolic chord registry. Lines are commands; blank lines are
ignored and `EXIT`/`QUIT` end the stream with status 0.

## Commands
- `ADD id=<1..9999> chord=<C|D|E|F|G|A|B> quality=<maj|min|dom7|dim|aug|sus2|sus4> beats=<1..16> velocity=<40..120>`
- `UPDATE id=<id> [chord=..] [quality=..] [beats=..] [velocity=..]`
- `REMOVE id=<id>`
- `INSPECT id=<id>`
- `FILTER [chord=..] [quality=..] [min_beats=..] [max_beats=..] [min_velocity=..] [max_velocity=..] [sort=id|chord|beats|velocity] [dir=asc|desc] [limit=<1..50>]`
- `REPORT`
- `ROLLBACK steps=<1..64>`

IDs are unique. Mutations are journaled before they take effect; `ROLLBACK`
restores the state before the last N successful mutations. Filtering uses
inclusive ranges, stable primary sorting, and ID-ascending tie breaks. REPORT
uses integer floor means, lower-middle integer medians for even counts, and
lexical tie breaks for top chord/quality.

Errors print one `ERR <CODE>` line and keep the process alive. Codes:
`ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR NO_HISTORY`,
`ERR EMPTY`.
