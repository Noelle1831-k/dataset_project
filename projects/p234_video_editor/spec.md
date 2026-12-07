# Video Editor CLI

Deterministic stdin/stdout editor. Blank lines are ignored. `QUIT` or EOF exits 0.
Tokens are whitespace separated and commands are case sensitive. Success prints
`OK ...`; every failure prints one `ERR <CODE>` line and processing continues.

## Model
A clip has `id`, `start` (ms), `duration` (ms), `kind` (`V` or `A`), `gain`
-3000..3000, `filter` (none/blur/sepia/mono/vivid), `intensity` 0..10000 and
`overlays` 0..64. IDs are 1..16 alphanumeric/underscore characters and unique.
At most 1000 clips.

## Commands
- `ADD id start duration kind gain` -> `OK ADD id`. start 0..1000000,
  duration 1..1000000. Duplicate ID is `ERR DUP`.
- `TRIM id duration` -> `OK TRIM id`. duration 1..1000000.
- `MERGE id1 id2 newid` -> `OK MERGE newid`. Both clips must exist with the same
  kind and be contiguous (`start2 == start1 + duration1`). New duration is the
  sum (max 1000000); gain and intensity are duration-weighted with truncation
  toward zero; overlays are capped at 64; filter is inherited from id1. Both old
  clips are removed.
- `EFFECT id filter intensity` -> `OK EFFECT id`.
- `AUDIO id gain` -> `OK AUDIO id`.
- `OVERLAY id count` -> `OK OVERLAY id` (absolute count).
- `UNDO` -> `OK UNDO action`, restoring the complete state before the latest
  successful mutation (`ADD`, `TRIM`, `MERGE`, `EFFECT`, `AUDIO`, `OVERLAY`).
  With no history: `ERR NOTHING`. UNDO is not itself undoable.
- `QUERY lo hi` -> header `QUERY count total_duration`, then one
  `C id start duration kind gain filter intensity overlays` line per clip
  intersecting the closed interval [lo, hi], sorted by start, then ID.
- `RANK k` -> header `RANK count`, then `R id score` lines. Score =
  `duration/10 + intensity*filter_weight/10000 + overlays*120 + gain/10`
  (signed division truncates toward zero; weights none=0, blur=200, sepia=400,
  mono=600, vivid=800). Order: score descending, start ascending, ID ascending.
  count is min(k, clip count), k >= 1.
- `STATS` -> `STATS n total_duration avg_duration median_duration overlays
  audio_sum filtered_count best_id`. avg truncates; median of an even count is
  the floor of the two middle durations; best_id is the rank-one clip, or `-`.
- `EXPORT lo hi` -> `EXPORT count source_duration cost`. Selected clips intersect
  [lo, hi]. Per clip cost = duration + duration*intensity/20000 + overlays*500 +
  abs(gain)*2, all integer arithmetic.

## Error codes
`ERR SYNTAX` unknown command/arity; `ERR ARG` malformed number/range/token;
`ERR ID` missing clip; `ERR DUP` duplicate ID; `ERR MERGE` non-contiguous or
kind-mismatched merge; `ERR LIMIT` capacity; `ERR NOTHING` empty undo.
