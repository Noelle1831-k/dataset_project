# Video Analytics — Line Protocol Engine

Deterministic stdin->stdout analytics over registered video assets, detected
action segments and camera movement traces. All numbers are integers; no
floating point is used anywhere.

## Commands

| Command | Form | Success output |
|---|---|---|
| ADDVID | `ADDVID <vid> <camera> <kind> <duration_ms>` | `OK ADDVID <vid>` |
| ADDSEG | `ADDSEG <vid> <action> <object> <count> <start_ms> <end_ms>` | `OK SEG <sid>` |
| MOVE | `MOVE <vid> <dx> <dy>` | `OK MOVE <vid> <path> <x> <y>` |
| DELVID | `DELVID <vid>` | `OK DEL <vid> <removed_segments>` |
| UNDO | `UNDO <n>` | `OK UNDO <applied>` |
| LIST | `LIST <vid>` | `SEG <sid> <action> <object> <count> <start> <end> <dur>` lines + `END <n>` |
| RANK | `RANK <kind> <k>` | `RANK <vid> <objects> <segs> <duration>` lines + `END <n>` |
| STATS | `STATS <scope>` where scope is a vid or `ALL` | `STATS <videos> <segs> <objects> <mean_dur> <median_dur> <max_count>` |

`QUIT` or EOF terminates with exit code 0. Blank lines are ignored.
Unknown commands print `ERR CMD`. Any error prints exactly one `ERR <CODE>`
line and execution continues (exit code stays 0).

## Validation

- `vid`: 1..32 chars, ASCII letters/digits/`_`/`-`.
- `camera`, `action`, `object`: same token rule, 1..32 chars.
- `kind`: `SECURITY`, `RETAIL`, `SPORTS`.
- `duration_ms`: 1..86400000.
- `count`: 1..1000; `start_ms` >= 0; `end_ms` > `start_ms`; `end_ms` <= video duration.
- `dx`, `dy`: -100000..100000.
- `n` for UNDO: 1..100000; applies `min(n, history_len)`.
- `k` for RANK: 1..100000; `kind` may also be `ALL`.

Semantic errors: `ERR ARGS` (syntax/type/range), `ERR NO_VID` (missing video),
`ERR DUP_VID` (duplicate registration), `ERR RANGE` (segment time window
violation), `ERR CMD` (unknown command).

## Semantics

- Segment ids are allocated monotonically and are never reused, even after undo.
- `MOVE` accumulates Manhattan path length, move count and a signed cursor.
- History keeps a full pre-image of the affected video for every mutation
  (`ADDVID`, `ADDSEG`, `MOVE`, `DELVID`); `UNDO` restores that pre-image.
  Reverting `ADDVID` removes the video, reverting `DELVID` re-inserts it with
  all of its segments.
- `UNDO` over the available history is clamped, never an error.

## Determinism

- `LIST`: by `start_ms`, then `end_ms`, then `sid`.
- `RANK`: total object count desc, segment count desc, duration asc, vid asc.
- `STATS` mean duration uses floor division on non-negative totals.
  Median is the lower median (`durations[(n-1)//2]`) for even counts.
