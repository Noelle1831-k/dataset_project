# Photo Filterizer — Model-B CLI Spec

Pure stdin/stdout line protocol. Blank lines are ignored. Every successful command emits one or more
canonical uppercase result lines. Invalid commands emit `ERR <CODE>` and keep exit status 0.
`EXIT`, `QUIT`, or EOF terminate with status 0.

## Commands

- `LOAD id=<photo_id> pixels=<1..1000000>` — register an untouched photo (`filter=none`, `intensity=0`).
- `APPLY id=<photo_id> filter=<bw|sepia|vintage|artistic> intensity=<0..100>` — apply a filter.
  Artistic requires at least `10000` pixels. Intensity `>= 90` adds ` alert=high`.
- `UPDATE id=<photo_id> intensity=<0..100>` — adjust the current filter's intensity.
- `ROLLBACK id=<photo_id>` — restore the photo state before its latest edit.
- `FILTER filter=<name>` optionally `min=<int> max=<int> order=<id|score|intensity> top=<N>` —
  list matching photos; default ordering is id ascending.
- `FILTER mode=leaderboard top=<N>` — ranked by score desc, revisions desc, then id asc.
- `INSPECT id=<photo_id>` — print one photo with exact score and revision facts.
- `REPORT` — aggregate counts, mean/median/percentile intensity basis points and filter usage.
- `EXIT` / `QUIT` — stop.

## Identifiers and arithmetic

IDs are 1–20 characters of ASCII letters, digits, `_` or `-`. All score and metric values are
non-negative integers. Score = `pixels // 100 + intensity * 7 + revisions * 3`. Percentile values are
basis points in `0..10000`, computed with floor division only.

## Error codes

`SYNTAX`, `ARG`, `RANGE`, `UNKNOWN_CMD`, `DUPLICATE`, `NOT_FOUND`, `NO_HISTORY`, `NO_MATCH`,
`POLICY`, `EMPTY`.
