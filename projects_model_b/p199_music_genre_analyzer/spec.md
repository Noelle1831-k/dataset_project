# Music Genre Analyzer — Model B

Pure stdin/stdout protocol. Blank lines ignored; `EXIT` or `QUIT` stops with code 0.
Tracks carry an id, symbolic genre, confidence (0..10000), energy (0..100), and tempo (40..300).
All arithmetic is integer-only. Errors print `ERR <CODE>` and processing continues.

Commands:
- `REGISTER id=<id> genre=<genre> confidence=<n> energy=<n> tempo=<n>`
- `UPDATE id=<id> [confidence=<n>] [energy=<n>] [tempo=<n>]`
- `REMOVE id=<id>`
- `ROLLBACK` (undo the most recent successful mutation)
- `FILTER [genre=<g>] [min_confidence=<n>] [max_confidence=<n>] [min_energy=<n>] [max_energy=<n>] [max_tempo=<n>] [sort=id|confidence|energy|tempo] [order=asc|desc] [limit=<n>]`
- `LEADERBOARD [metric=confidence|energy|tempo] [genre=<g>] [limit=<n>]`
- `INSPECT id=<id>` or `INSPECT summary=1`

Genres: rock, pop, jazz, electronic, hiphop, classical, folk, ambient.
Tiers: high confidence >= 8500, medium >= 6500, otherwise low.
