# VideoMotion CLI Specification

A deterministic stdin/stdout engine for motion events on a video timeline.
Each event is `id start end score`, where `0 <= start < end <= 1000000`,
`1 <= id <= 1000000000`, and `0 <= score <= 10000`.

## Commands
- `ADD id start end score` -> `OK ADD id` or `ERR DUP_ID`
- `UPDATE id start end score` -> `OK UPDATE id` or `ERR NOT_FOUND`
- `DELETE id` -> `OK DELETE id` or `ERR NOT_FOUND`
- `UNDO` -> `OK UNDO id` or `ERR NO_UNDO`
- `QUERY from to` -> `OK QUERY n`, then `E id start end score` for events
  satisfying `start < to && end > from`, sorted by start, end, id.
- `RANK k` -> `OK RANK n`, then `R id score` for the top `min(k,n)` events,
  sorted by score descending, start ascending, id ascending.
- `STATS` -> `OK STATS count total_duration union_coverage mean_score median_score`.
  Median is the floor of the middle value or the floor of the mean of the two
  middle scores. Union coverage merges events whose intervals touch.

Blank lines are ignored. `QUIT` and EOF terminate with status 0.
Malformed command shapes emit `ERR SYNTAX`, invalid numeric/domain arguments
emit `ERR ARG`, and unknown commands emit `ERR CMD`. All errors exit 0.
