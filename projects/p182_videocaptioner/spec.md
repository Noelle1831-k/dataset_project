# VideoCaptioner CLI specification

Line protocol on stdin/stdout. Blank lines are ignored; `QUIT` or EOF exits 0.
Every token is whitespace separated. Caption text is the free-form remainder of
the `CAP` line (inner whitespace collapsed to single spaces, max 60 chars).
All numbers are integers (milliseconds). Errors print `ERR <CODE>` and never
change state. Every successful command prints `OK ...`.

## Commands

* `VIDEO <vid> <title> <durationMs>` - register a video (vid/title <= 16 chars
  alphanumeric or `_`, duration in `1..7200000`). Duplicate vid is `ERR DUP`.
  Reply: `OK VIDEO <vid> <durationMs>`.
* `CAP <vid> <startMs> <endMs> <text>` - append a caption segment with a fresh
  global id. Requires `0 <= start < end <= duration`, text `1..60` chars.
  Unknown video `ERR NOVID`, bad range `ERR RANGE`, bad text `ERR TEXT`,
  more than 400 segments `ERR FULL`.
  Reply: `OK CAP <segId> <startMs> <endMs>`.
* `DROP <segId>` - delete a segment. Unknown id `ERR NOSEG`.
  Reply: `OK DROP <segId>`.
* `STYLE <vid> <font> <size> <color>` - set caption style; font/color tokens
  <= 16 chars, size in `8..96`. Reply: `OK STYLE <font> <size> <color>`.
* `LIST <vid>` - reply `OK LIST <n>` then one `SEG <id> <start> <end> <text>`
  line per segment ordered by (start asc, id asc).
* `FIND <vid> <needle>` - case-insensitive substring match over caption text,
  same ordering and `SEG` shape; `OK FIND <n>` header.
* `RANK <vid> <k>` - score each segment `(end-start) * (wordCount+1)`, sort by
  score desc, then start asc, then id asc; emit the first k (clamped to n).
  `k < 1` is `ERR ARGS`. Header `OK RANK <kUsed>`, then
  `TOP <rank> <id> <score>` with rank starting at 1.
* `STATS <vid>` - `count`, `total` (sum of durations), `coverage` in basis
  points `total*10000/duration` (floor), `mean` (floor), `median` (mean of the
  two middles floored for even counts), `longest` (largest duration, id asc
  tie-break, `0` when empty). Reply:
  `OK STATS count=<n> total=<t> coverage=<bp> mean=<m> median=<md> longest=<id>`
  plus `OVERLAP <pairs>` when at least one pair of segments overlaps.
* `EXPORT <vid> <srt|vtt>` - header `OK EXPORT <fmt> <n>`, then
  `CUE <i> <start> <end> <text>` with `HH:MM:SS,mmm` for srt and
  `HH:MM:SS.mmm` for vtt, i starting at 1, time ordering as `LIST`.
* `UNDO` - revert the most recent successful mutation (VIDEO, CAP, DROP,
  STYLE). Empty stack is `ERR UNDO`. Reply `OK UNDO <VIDEO|CAP|DROP|STYLE>`,
  or `OK UNDO VIDEO <vid>` for a video removal.

## Error codes

`ERR CMD`, `ERR ARGS`, `ERR ID`, `ERR DUR`, `ERR RANGE`, `ERR TEXT`,
`ERR DUP`, `ERR NOVID`, `ERR NOSEG`, `ERR FULL`, `ERR FMT`, `ERR UNDO`.

History keeps the last 32 mutations. Video capacity 64, segments 400 total.
