# VideoCaptioner Model-B CLI

A line-oriented, deterministic caption-track engine. Input is UTF-8 on stdin; each
non-blank line is one command. Output is ASCII on stdout, one or more lines per
successful command. Invalid input prints `ERR <CODE>` and never stops the session.
`EXIT`, `QUIT`, or EOF ends the process with status 0.

## Commands

- `REGISTER id=<id> lang=<2-4 uppercase letters> duration_ms=<int>`
  Creates a caption track with a stable registration order.
- `CAPTION track=<id> start=<ms> end=<ms> text=<token> size=<4..144> color=<WHITE|YELLOW|CYAN|GREEN|MAGENTA> confidence=<0..10000>`
  Adds one caption cue. Start must be non-negative, end must exceed start and fit
  inside the track duration. Starts are unique per track and a track holds at most
  64 cues.
- `UPDATE track=<id> start=<ms> [end=<ms>] [text=<token>] [size=<int>] [color=<name>] [confidence=<bps>]`
  Changes at least one field of the cue beginning at `start`.
- `REMOVE track=<id> start=<ms>`
  Removes one cue and records its inverse for rollback.
- `ROLLBACK steps=<n>`
  Reverts the last `n` successful mutations in LIFO order. A rollback is not itself
  journaled.
- `FILTER [track=<id>] [lang=<code>] [color=<name>] [min_conf=<bps>] [max_conf=<bps>] [min_duration=<ms>] [sort=<conf|start|end|track>] [order=<asc|desc>] [limit=<1..1000>]`
  Scans all cues and returns a deterministic ordered result set. Defaults are
  `sort=conf`, `order=desc`, `limit=1000`. Ties always use track id, start, then end
  ascending, independent of the primary direction.
- `REPORT [track=<id>] [top=<1..10>]`
  Without `track`, prints a global numeric summary plus a top-track leaderboard.
  With `track`, prints that track summary and all its cues in start order.

## Error codes

`SYNTAX` malformed line/key/value shape, `ARG` invalid type/range/key, `UNKNOWN`
unknown command, `DUP` duplicate entity/start, `NOTFOUND` unknown track/cue,
`LIMIT` capacity reached, `RANGE` rollback beyond history, `EMPTY` empty journal.

## Numeric policy

All values are integers. Confidence is basis points (0..10000). Averages use
non-negative floor division. Median is the floor of the two central values for an
even count. P95 is nearest-rank. Outliers use Tukey-style fences around integer
quartiles with a 3/2 IQR multiplier. No floating point is used for decisions.
