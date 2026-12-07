# Batch Image Resizer Protocol

All input is read line by line from stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Successful commands print one or more result lines; invalid commands print exactly `ERR <CODE>`
and processing continues. All arithmetic is non-negative integer arithmetic with floor division.

## Commands

- `ADD <id> <format> <src_w> <src_h> <box_w> <box_h>` creates a PENDING image.
  `id` is 1..999999, dimensions are 1..10000, format is JPEG, PNG or GIF (case-insensitive).
  The default mode is FIT and the default algorithm is BILINEAR. Output dimensions are planned
  immediately and returned as `OK ADD <id> <out_w> <out_h>`.
- `SET <id> <mode> <algo>` changes resize mode and algorithm, replans dimensions, clears committed
  output bytes, and resets status to PENDING. Modes: FIT, FILL, STRETCH. Algorithms: NEAREST,
  BILINEAR, LANCZOS. Reply: `OK SET <id> <MODE> <ALGO> <out_w> <out_h>`.
- `RESIZE <id>` commits a PENDING image. Reply:
  `OK RESIZE <id> <out_w> <out_h> <out_bytes> <saved_bytes>`.
- `DEL <id>` removes an image. Reply: `OK DEL <id>`.
- `UNDO` restores the image table from before the latest successful ADD, SET, RESIZE or DEL.
  Reply: `OK UNDO <ACTION>`. Up to 128 snapshots are retained.
- `LIST [PENDING|DONE]` lists matching images in ascending id order. The first line is
  `LIST <count>`, followed by `ITEM <id> <FORMAT> <src_w> <src_h> <box_w> <box_h> <MODE>
  <ALGO> <STATUS> <out_w> <out_h> <out_bytes> <saved_bytes>`.
- `RANK <k>` ranks DONE images by saved bytes descending, then id ascending; returns at most k.
  The first line is `RANK <returned>` and each row is `R <position> <id> <saved_bytes> <ratio_bp>`.
- `STATS` prints one line:
  `STATS total=<n> pending=<n> done=<n> done_pixels=<n> done_bytes=<n> source_bytes=<n>
  saved=<n> avg_bp=<n> best_id=<id>`. `best_id` is the DONE image with greatest saved
  bytes, using the smallest id to break ties (0 when none are done).

## Dimension planning

- FIT: scale both axes by the largest common factor that fits inside the box while preserving
  aspect ratio. Integer plan: `scale = min(box_w*10000/src_w, box_h*10000/src_h)`;
  `out_w = max(1, src_w*scale/10000)`, `out_h = max(1, src_h*scale/10000)`.
- FILL and STRETCH: `out_w = box_w`, `out_h = box_h`. FILL models cover-and-crop, STRETCH
  models direct stretching.

## Byte model

`channels`: JPEG=3, PNG=4, GIF=3. Source bytes are `src_w*src_h*channels`.
Estimated output bytes = `out_w*out_h*channels*format_bp*algo_bp/100000000`, clamped to at least 1.
`format_bp`: JPEG=3500, PNG=6000, GIF=5000. `algo_bp`: NEAREST=10000, BILINEAR=11000,
LANCZOS=12500. `saved = source_bytes - out_bytes` and may be negative.
`ratio_bp` is `out_bytes*10000/source_bytes` for the ranked image.

## Errors

`ERR UNKNOWN_COMMAND`, `ERR ARG_COUNT`, `ERR BAD_INT`, `ERR BAD_ID`, `ERR BAD_FORMAT`,
`ERR BAD_DIMENSION`, `ERR BAD_MODE`, `ERR BAD_ALGO`, `ERR BAD_STATUS`, `ERR DUPLICATE_ID`,
`ERR NOT_FOUND`, `ERR ALREADY_DONE`, `ERR EMPTY_HISTORY`, `ERR BAD_K`, `ERR NO_DATA`.
