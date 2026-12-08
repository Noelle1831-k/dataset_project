# Photo Background Changer (Model B)

A symbolic, deterministic photo-matte editing engine. Images are integer
metadata records; selection is a rectangular mask. No pixels, files, network,
time, or random state are used. Commands read from stdin, write to stdout, and
invalid input always yields one `ERR <CODE>` line with exit status 0.

## Commands

- `REGISTER id=... width=... height=... subject_px=... bg_style=...`
  Creates a photo in state `ready`. `width,height` are 1..20000,
  `subject_px` is 0..width*height, and `bg_style` is `color|blur|gradient`.
  Initial score is `6000 + coverage_bp // 4`, where
  `coverage_bp = subject_px*10000/(width*height)`.
- `MASK id=... x=... y=... w=... h=... op=add|cut`
  Clips the rectangle to the image, then adds or cuts its area from the
  selected mask. `mask_px` stays within `0..width*height`, state becomes
  `edited`, and the score becomes
  `10000 - abs(mask_px-subject_px)*10000 // max(1,subject_px)` clamped to
  `0..10000`.
- `REPLACE id=... bg_style=...`
  Replaces the background style. Fails with `ERR EMPTY` when the mask is zero.
  The replaced pixel count is `width*height-mask_px`.
- `REFINE id=... radius=... tolerance=...`
  `radius` is 0..20 and `tolerance` is 0..100. The refined quality value is
  `5000 + tolerance*40 + (20-radius)*100` (capped at 10000) and the new score
  is `(score*2 + quality)//3`.
- `FILTER [bg_style=...] [state=...] [min_score=...] [max_score=...]
  [sort=score|id|mask_px] [order=asc|desc] [limit=0..100]`
  Prints `OK FILTER count=N` then up to `limit` matching `ROW` lines. Count is
  the number of matches before limiting. Ties always use ascending id.
- `REPORT id=...` prints a detail line; `REPORT` alone prints an aggregate
  `SUMMARY` line with integer mean, median, minimum, maximum, and style counts.
  Median for an even population is the floor average of the two middle values.
- `ROLLBACK id=... [steps=1]` restores the photo snapshot `steps` versions
  back, truncating newer snapshots. Missing history is `ERR VERSION`.
- `EXIT`, `QUIT`: stop successfully. Blank lines are ignored.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR EMPTY`, `ERR VERSION`. Unknown or duplicate keys, malformed tokens,
invalid enum values, and out-of-range values are rejected before mutation.
Integer arithmetic is exact and non-negative throughout.
