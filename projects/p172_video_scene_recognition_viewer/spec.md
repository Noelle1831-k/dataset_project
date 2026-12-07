# Video Scene Recognition Viewer

A deterministic stdin/stdout line-protocol engine. Input is whitespace separated.
Blank lines are ignored; `QUIT` or EOF exits with status 0. Invalid commands print
`ERR <CODE>` and processing continues.

## Model

A video has an `id`, a single-token `title`, and a `duration_ms` in
`1000..3600000`. Frames have a timestamp `ts` in `0..duration_ms-1`, brightness,
motion and hue in `0..100`, `0..100`, `0..359`. Frames are unique by timestamp.
Scene recognition scans frames in timestamp order. A new scene starts at the first
frame and before frame `i` when any of these is true:

* `abs(brightness[i] - brightness[i-1]) >= 18`
* `motion[i] >= 60`
* circular hue distance `>= 45` where distance = `min(abs(a-b), 360-abs(a-b))`

A scene stores its start timestamp, inclusive end timestamp (the next scene start
minus one, or `duration_ms-1` for the last scene), frame count, floor-average
brightness, peak motion, and floor-average hue.

## Commands

* `VIDEO NEW <id> <title> <duration_ms>` creates a video.
* `VIDEO SET <id> <title> <duration_ms>` updates metadata; duration must exceed
  the largest stored frame timestamp.
* `VIDEO DEL <id>` deletes a video and all frames.
* `VIDEO GET <id>` prints `DETAIL <id> <title> <duration> <frames> <scenes>`.
* `FRAME PUT <id> <ts> <brightness> <motion> <hue>` inserts or replaces a frame.
* `FRAME DEL <id> <ts>` removes a frame.
* `SCENE <id> [limit]` prints `COUNT <total>` then chronological scene rows.
* `QUERY VIDEOS <min_scenes>` filters videos by scene count.
* `QUERY SCENES <metric> <lo> <hi>` performs an inclusive range scan. Metrics are
  `brightness`, `motion`, `frames`, `span`; rows sort by value, video id, start.
* `TOP <k> <metric>` ranks videos by descending `scenes`, `frames`, `duration`,
  or `motion` (maximum scene peak motion), breaking ties by ascending id.
* `STATS <id|ALL>` prints integer aggregates including mean and median scene span.
* `UNDO <steps>` restores up to the requested number of state mutations.

## Limits and errors

At most 32 videos, 256 frames per video and 16 undo snapshots. Error codes:
`SYNTAX`, `CMD`, `ARG`, `DUP`, `NOTFOUND`, `CAPACITY`, `RANGE`, `METRIC`,
`NOFRAMES`, `UNDO`. All arithmetic is exact integer arithmetic; averages use
floor division on non-negative values.
