# p388_photo_filter_organizer

Deterministic stdin/stdout photo-filter organizer. Every command writes either a
result line or `ERR <CODE>`; invalid input never terminates the process.

## Filter record
`id` (positive integer), `name` (single token <=32), `category` (single token
<=24), `tags` (comma-separated tokens, `-` means none, at most 6), `strength`
(integer 0..100), `favorite` (0 or 1). Capacity is 200 filters.

Composite score: `strength*2 + tag_count*7 + favorite*25 + len(name)`.

## Commands
- `ADD id name category tags strength [favorite]` -> `OK ADD id`
- `UPDATE id field value` (name/category/tags/strength/favorite) -> `OK UPDATE id field`
- `DELETE id` -> `OK DELETE id`
- `GET id` -> `FILTER id name category tags strength favorite score`
- `LIST category|* tag|* min max` -> `COUNT n` then id-ascending `FILTER` rows
- `RANK k category|*` -> `RANKED n` then `id score` rows by score desc, id asc
- `STATS [category|*]` -> deterministic aggregate report
- `BATCH category|* delta` -> `OK BATCH n`; clamps strengths to 0..100, one undo step
- `HISTORY` -> `HISTORY n`
- `UNDO` -> `OK UNDO remaining`, or `ERR NO_UNDO`
- `QUIT` / `EXIT` / EOF stops with status 0; blank lines are ignored.

## Error codes
`ARGS CMD NUM RANGE NOT_FOUND DUP_ID FIELD TOKEN TAGS CAPACITY NO_UNDO`

## Statistics lines
`COUNT`, `TOTAL_STRENGTH`, `MEAN_STRENGTH` (floor), `MEDIAN_STRENGTH`, `MIN_STRENGTH`,
`MAX_STRENGTH`, `FAVORITES`, `TAG_TOTAL`, `CATEGORIES`, `TOP_CATEGORY name count`.
The mean is integer floor division; the even-count median is the floor of the two
middle values. `TOP_CATEGORY` ties resolve by category name ascending.
