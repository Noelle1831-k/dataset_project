# Photo Frame Organizer — CLI Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. Each line is one command.
All numeric values are non-negative integers (basis points 0..10000 for ratings).
On any malformed input print `ERR <CODE>` and continue with exit code 0.

## Commands

- `FRAME <id> <name> <category> <width> <height> <rating_bp>` — register a frame.
  id: lowercase alnum/_ token; name: token; category: token; width/height in 1..9999;
  rating_bp in 0..10000. Duplicate id -> `ERR DUP_ID`.
- `CATEGORY <name> <theme>` — create a category. Duplicate -> `ERR DUP_CAT`.
- `TAG <frame_id> <tag>` — attach tag (dedup per frame). Unknown frame -> `ERR NO_FRAME`.
- `UPDATE <frame_id> <rating_bp>` — set rating. Unknown -> `ERR NO_FRAME`; bad rating -> `ERR RANGE`.
- `DELETE <frame_id>` — remove frame. Unknown -> `ERR NO_FRAME`.
- `SEARCH <category|*> <min_rating_bp> <tag|->` — list matching frames as
  `FOUND <n>` then one `FRAME <id> <name> <category> <rating>` line per frame, ordered by
  rating desc, then id asc. `*` matches any category, `-` matches any tag.
- `APPLY <photo_id> <frame_id>` — apply frame to photo; records history entry.
  Unknown photo is created implicitly; unknown frame -> `ERR NO_FRAME`.
  Output `APPLIED <photo_id> <frame_id>`.
- `RANK <k>` — top-k frames by rating desc, id asc: `RANK <count>` then `#<pos> <id> <rating>`.
  k must be 1..100 -> else `ERR RANGE`.
- `STATS` — `STATS <frames> <categories> <tags_total> <applied> <mean_bp> <median_bp>` followed by
  `HOT <n> MEAN <mean> MEDIAN <median>`; mean/median are floor integer values over ratings (0 when empty).
- `CATLIST <category>` — `CATLIST <n>` then `CAT <category> <id> <rating>` sorted as SEARCH.
- `TAGSCAN <tag>` — `TAGSCAN <n>` then `TAGGED <tag> <id>` sorted by id.
- `PHOTO <photo_id>` — `PHOTO <photo_id> <frame_id>` or `ERR NO_PHOTO`.
- `HISTORY` — `HISTORY <n>` then `EV <seq> <kind> <a> <b>` most recent first.
- `UNDO` — revert last mutating operation (FRAME/CATEGORY/TAG/UPDATE/DELETE/APPLY).
  `UNDO OK <kind>` or `ERR NO_HISTORY`.
- `QUIT` — exit 0.

Unrecognized command -> `ERR CMD`.
