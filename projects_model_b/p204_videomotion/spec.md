# VideoMotion — headless motion-index protocol (Model B)

Line protocol on stdin/stdout. One command per line, whitespace separated,
arguments are `key=value` tokens. Blank lines are ignored. `EXIT`, `QUIT` or
EOF terminate with status 0. Every rejection prints a single `ERR <CODE>`
line and still exits 0. Integer-only arithmetic: motion is measured in basis
points (`bps`), 0..10000, and every division is a floor division of
non-negative integers.

## State

- `clips`: ordered map `id -> Clip(frames, duration_ms, sparse frame->bps)`.
- `journal`: bounded stack (cap 128) of inverse operations used by `ROLLBACK`.
- Aggregate counters per clip are maintained on every mutation.

## Commands

### `ADD id=<id> frames=<n> duration_ms=<ms>`
Registers a clip. `id` is 1..32 chars from `[A-Za-z0-9_-]`; `frames` is
1..100000; `duration_ms` is 0..86400000. Duplicate ids are refused.
Reply: `OK ADD <id> frames=<n>`.

### `MARK clip=<id> frame=<f> bps=<b>`
Records or overwrites the motion sample for one frame. `f` must be inside
`0..frames-1`, `b` inside `0..10000`. Reply: `OK MARK <id> frame=<f> bps=<b>`.

### `TRACK clip=<id> start=<s> end=<e>`
Read-only scan of the inclusive frame window. Reply:
`OK TRACK <id> start=<s> end=<e> count=<n> mean=<m> peak=<p> peak_bps=<pb> span=<sp>`
where `count` counts marked frames, `mean` is `floor(sum/count)` (0 when
empty), `peak` is the highest-bps frame with the smallest frame index as
tie-break (`-1` when empty), `peak_bps` is 0 when empty, and `span` is
`last - first` (0 when fewer than two samples).

### `FILTER clip=<id> min_bps=<b> [start=<s>] [end=<e>]`
Read-only predicate scan, window defaults to the whole clip. First line:
`OK FILTER <id> count=<n>`, then one `FRAME <f> <bps>` line per match in
ascending frame order.

### `LEADERBOARD clip=<id> k=<k>`
Top-K motion hotspots, `k` in 1..50. First line: `OK LEADERBOARD <id> count=<n>`,
then `RANK <r> frame=<f> bps=<b>` with `bps` descending and frame ascending
as tie-break.

### `REPORT clip=<id>`
Reply: `OK REPORT <id> marks=<n> sum=<s> mean=<m> median=<md> p90=<p> peak=<p> peak_bps=<pb> coverage=<cov>`
with `coverage = floor(marks * 10000 / frames)`, `median` the middle of the
sorted samples (floor mean of the two middles for even counts) and
`p90 = sorted[(n-1)*90/100]`. Empty clips report zeros and `peak=-1`.

### `ROLLBACK`
Restores the state before the most recent successful mutation. Replies
`OK ROLLBACK depth=<remaining>` or `ERR EMPTY_JOURNAL`.

## Error codes

`ERR SYNTAX` (malformed token / duplicate key), `ERR ARG <key>` (missing,
unknown or undecodable argument), `ERR RANGE <value>` (numeric outside
bounds), `ERR UNKNOWN_CMD`, `ERR NO_CLIP <id>`, `ERR DUP_ID <id>`,
`ERR EMPTY_JOURNAL`.

## Determinism

No clock, no randomness, no files. Tie-breaks are explicit. Output is fully
determined by the input transcript.
