# Animation Creator — Model-B specification

Pure line-oriented stdin/stdout engine. Blank lines are ignored. `EXIT`, `QUIT` and EOF
end the process with status 0. Malformed commands print `ERR <CODE>` and keep running.

## Model

A project stores up to 32 named animation tracks. Each track has `fps` (1..120),
`duration` (1..10000 frames), and up to 256 keyframes. A keyframe has a integer frame
(0..duration), a non-negative value (0..10000), and one of `linear`, `ease_in`,
`ease_out`, `ease_in_out`. Track names are lowercase ASCII `[a-z][a-z0-9_-]*` (max 32).
Track and keyframe frames are unique.

Commands accept `key=value` arguments in any order. Unknown, duplicate, or missing
arguments are errors. All integer parsing is strict decimal.

## Commands

- `REGISTER track=<name> fps=<int> duration=<int>` -> `OK REGISTERED track=... fps=... duration=...`
- `KEYFRAME track=<name> frame=<int> value=<int> easing=<enum>` -> `OK KEYFRAME track=... frame=... value=... easing=... count=<n>`
- `REMOVE track=<name> frame=<int>` -> `OK REMOVED track=... frame=... count=<n>`
- `ROLLBACK n=<int>` -> `OK ROLLBACK n=... tracks=<n>`; undo the previous n mutations.
- `FILTER [track=] [easing=] [frame_min=] [frame_max=] [value_min=] [value_max=] [sort=frame|value|track] [order=asc|desc] [limit=]`
  -> `FILTER count=<n>` plus `TRACK <name> FRAME <f> VALUE <v> EASING <e>` per row.
  Defaults: sort=frame, order=asc, limit=1000. Range bounds are inclusive; limit 1..10000.
- `REPORT track=<name>` -> `REPORT track=... count=... min=... max=... mean=... median=... p90=... score=...`
  Mean, median and score use non-negative integer floor division. For even counts the
  median is the floor average of the two central values. p90 index is `(n-1)*90//100`;
  score is `(mean + median + p90)//3`. An empty track reports `ERR EMPTY`.
- `LEADERBOARD metric=<count|span|mean|score> [limit=<int>]` -> `LEADERBOARD metric=...`
  plus `RANK <i> track=<name> value=<metric>`. Default limit 3, range 1..32.
  Sort metric descending, then track name ascending. Empty tracks contribute zero.

The journal keeps the most recent 128 pre-mutation snapshots. `ROLLBACK n` requires
`1 <= n <= journal size`; it restores the snapshot from n mutations ago and removes
those entries. Successful registrations, keyframe changes, and removals are journalled.

## Errors

`SYNTAX`, `UNKNOWN`, `MISSING`, `ARG`, `RANGE`, `NAME`, `DUPLICATE`, `NOT_FOUND`,
`EMPTY`, `ROLLBACK`, `LIMIT`. Errors always exit 0 and never terminate input processing.
