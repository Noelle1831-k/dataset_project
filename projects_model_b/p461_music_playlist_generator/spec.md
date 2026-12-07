# Music Playlist Generator — Model B line protocol

All commands are one line on stdin. Tokens are `key=value`; blank lines are ignored.
`EXIT` or `QUIT` (with no arguments) terminates with status 0. Errors print one line
starting `ERR <CODE>` and never terminate the process.

## Vocabulary
- genre: `pop rock hiphop jazz electronic classical`
- mood: `happy sad energetic calm focus`
- id: 1..24 chars from letters, digits, `_`, `-`
- title/artist: one non-empty token without `|`, `=`, or whitespace

## Commands
- `REGISTER id=<id> title=<w> artist=<w> genre=<genre> mood=<mood> bpm=<40..200> duration=<10..600> energy=<0..100> rating=<0..100>`
  / `OK REGISTER id=<id>`; requires all eight fields exactly once.
- `UPDATE id=<id> field=value ...` / `OK UPDATE id=<id> fields=<n>`; at least one editable field
  (`title artist genre mood bpm duration energy rating`) and no duplicate field.
- `REMOVE id=<id>` / `OK REMOVE id=<id>`; journaled.
- `FILTER [genre=] [mood=] [min_rating=] [max_bpm=] [sort=id|bpm|rating|duration|title] [order=asc|desc] [limit=]`
  / header `FILTER count=<n>` then rows. Defaults: sort=id, order=asc, no limits.
- `PLAYLIST mood=<mood>|ANY genre=<genre>|ANY minutes=<1..600>`
  / header `PLAYLIST count=<n> total_duration=<n> total_score=<n>`, then
  `PICK <rank> <id> <title> <duration> <score>`. Candidates match both non-ANY filters.
  Score is `rating*3 + energy + (100 - abs(bpm-120))`. Selection is a deterministic
  best-density-first greedy: `score*1000 // duration` descending, then score descending,
  duration ascending, id ascending; a song is skipped when it would exceed the target.
- `ROLLBACK steps=<1..1000>` / `ROLLBACK reverted=<n> remaining=<m>`; reverses the newest
  journal entries. If fewer than `steps` entries exist, `ERR ROLLBACK_RANGE`.
- `REPORT [genre=] [mood=]` / `REPORT count=<n> duration=<sum> mean_duration=<n>
  median_duration=<n> p90_rating=<n> avg_rating=<n> outliers=<n> top_genre=<g>
  top_mood=<m>`. Empty selection is `ERR EMPTY`.
- `EXIT` / `QUIT` end the engine.

`SONG <id> <title> <artist> <genre> <mood> <bpm> <duration> <energy> <rating>` is the
canonical filter row. `REPORT` uses the lower median for even cardinalities and
nearest-rank p90 (`ceil(0.9*n)-1`). All arithmetic and tie-breaks are integer exact.
