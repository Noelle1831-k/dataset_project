# VideoHighlighter Model-B CLI Spec

## Protocol
Read stdin one line at a time; write stdout lines. Blank lines are ignored.
`EXIT` or `QUIT` (with no arguments) stops the engine with exit code 0.
Unknown commands and wrong arity produce `ERR SYNTAX` and processing continues.
Identifiers are 1..16 ASCII letters, digits, `_`, or `-`; bad identifiers give `ERR ARG`.
Integer tokens are optional `-` followed by decimal digits. Bad tokens give `ERR TYPE`;
syntactically valid values outside `[-1000000000, 1000000000]` give `ERR RANGE`.

## State
A video has an id, duration in milliseconds, and at most one segment per segment id.
A segment has `sid`, `start_ms`, `end_ms`, and an integer engagement score `0..10000`.
Segments may overlap as candidates; a final reel may not contain overlapping segments.

## Commands
- `REGISTER <video_id> <duration_ms>`: duration `1000..3600000`. Duplicate id -> `ERR EXISTS`.
  Output `OK REGISTERED <id> <duration> 0`.
- `ADD <video_id> <sid> <start> <end> <score>`: start/end inside video,
  `end - start >= 100`, score `0..10000`. Missing video -> `ERR NOTFOUND`; duplicate sid
  -> `ERR EXISTS`; bad interval -> `ERR RANGE`. Output `OK ADDED <id> <sid> <segment_count>`.
- `UPDATE <video_id> <sid> <score>`: change only the score.
  Output `OK UPDATED <id> <sid> <score>`.
- `REMOVE <video_id> <sid>`: delete the segment.
  Output `OK REMOVED <id> <sid> <segment_count>`.
- `ROLLBACK <steps>`: steps `1..1000`; undo the last successful mutations, restoring a
  snapshot and discarding those history entries. Too few snapshots -> `ERR EMPTY`.
  Output `OK ROLLBACK <steps> <video_count> <segment_count>`.
- `REPORT <video_id> <budget_ms>`: budget `100..video duration`. Sort candidates by score
  descending, length ascending, start ascending, sid ascending. Greedily accept any segment
  that fits the remaining budget and does not overlap an accepted segment. Emit accepted
  segments in chronological order. Output
  `REEL <id> <used_ms> <score_total> <count> <sid...>`; no selection -> `ERR EMPTY`.
- `LEADERBOARD <k> [min_total] [min_segments]`: `k 1..100`, defaults 0/0, min_total
  `0..1000000000`, min_segments `0..1000`. Keep videos whose summed scores and segment
  counts meet the inclusive thresholds; sort by total descending, count descending, id
  ascending; take k. Output `RANK <rank> <id> <total> <count> <duration> <avg>`
  per row (avg is the integer floor mean, or zero for an empty pool) or `OK EMPTY`.

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR TYPE`, `ERR RANGE`, `ERR EXISTS`, `ERR NOTFOUND`, `ERR EMPTY`.
All errors are written on stdout and leave process exit code 0. Failed operations do not
mutate state and do not create rollback snapshots.
