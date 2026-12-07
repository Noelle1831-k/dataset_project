# VideoHighlighter — Line Protocol Specification

Deterministic, integer-only highlight-reel planner. Input arrives on `stdin`, one
command per line; output goes to `stdout`. Blank lines are ignored, `QUIT` and
`EOF` both terminate with exit code `0`. Every rejected command prints exactly one
`ERR <CODE>` line and never aborts the process.

## State

* `clips` — registry keyed by clip id, capacity `200`.
* `target_ms` (default `60000`), `max_clips` (default `10`), `min_score` (default `0`).
* undo stack of full state snapshots, depth limited to `100` (oldest dropped).

## Clip validity

`id` — 1..16 chars from `a-z A-Z 0-9 _ -`. `start` in `0..3600000`,
`end` in `1..3600000`, `end > start`, `score` in `0..1000`.

## Commands

### `CONFIG <target_ms> <max_clips> <min_score>`
`target_ms` in `1..3600000`, `max_clips` in `1..100`, `min_score` in `0..1000`.
Reply `OK CONFIG <target_ms> <max_clips> <min_score>`.

### `ADD <id> <start_ms> <end_ms> <score>`
Reply `OK ADD <id> <count>` where `count` is the registry size after the insert.
Errors: `ERR DUPLICATE` (id present), `ERR CAP` (registry full), `ERR ID`,
`ERR TYPE`, `ERR RANGE`.

### `UPDATE <id> <score>`
Reply `OK UPDATE <id> <score> <count>`. Errors: `ERR NOTFOUND`, `ERR TYPE`,
`ERR RANGE`.

### `DEL <id>`
Reply `OK DEL <id> <count>`. Errors: `ERR NOTFOUND`, `ERR ID`.

### `UNDO`
Restores the state captured before the most recent successful `CONFIG`, `ADD`,
`UPDATE` or `DEL`. Reply `OK UNDO <remaining_depth>`. Error: `ERR EMPTY`.

### `BUILD`
Selects the reel. Eligible clips satisfy `score >= min_score`. Ordering is a total
order: score descending, then duration ascending, then `start_ms` ascending, then
id ascending (lexicographic bytes). Greedy scan admits a clip only when it does not
overlap any already-admitted clip, `count < max_clips`, and
`total_ms + duration <= target_ms`; the scan stops as soon as `count == max_clips`
or `total_ms >= target_ms`. Intervals `[start, end)` touch-only pairs do not overlap.

```
REEL <count> <total_ms> <sum_score> <avg_score> <skipped>
H <id> <start_ms> <end_ms> <score>        (one line per admitted clip, in admit order)
```

`avg_score = sum_score / count` (floor, `0` when empty); `skipped` is
`registry_size - admitted_count`.

### `LIST` and `LIST <min_score> <max_score>`
Without arguments lists the whole registry; with two arguments filters to
`min_score <= score <= max_score` (both in `0..1000`, `min <= max`). Rows are
ordered by id ascending. Format:

```
LIST <count>
C <id> <start_ms> <end_ms> <score>
```

### `STATS`
```
STATS <count> <total_ms> <min_score> <max_score> <avg_score> <median_score> <overlap_pairs>
```
`min_score`/`max_score` are `-1` when empty. `median_score` is the middle value for
an odd count and `(lo + hi) / 2` floored for an even count. `overlap_pairs` counts
unordered pairs of distinct registered clips whose intervals overlap.

## Error codes

`ERR CMD`, `ERR ARGS`, `ERR TYPE`, `ERR RANGE`, `ERR ID`, `ERR NOTFOUND`,
`ERR DUPLICATE`, `ERR CAP`, `ERR EMPTY`.
