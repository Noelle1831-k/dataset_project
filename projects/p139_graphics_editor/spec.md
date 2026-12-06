# p139_graphics_editor — Symbolic Layered Raster Editor

A deterministic, integer-only layered image-metadata editor over stdin/stdout.

## Model
Each *layer* has: `id` (string of letters/digits/underscore, <=16 chars), `w`, `h`
(pixels, 1..4096), `bright` (-100..100), `contrast` (-100..100), `pixels`
(integer exposure sum), `rev` (revision, starts 1), `parent` (id or `-`),
`tag` (string, default `-`), `font` (int 1..99), `shape` (string default `-`).
Global `UNDO` history is a stack of full snapshots (max 32); a snapshot is
replayed atomically. Every mutating command pushes a snapshot first and on
failure the snapshot is popped (no net history change).

## Protocol
One command per line, whitespace separated; `#` starts a comment; blank lines
ignored; `EOF`/`QUIT` -> exit 0. Every output line is one token row.

## Commands
- `LAYER id w h` — create a layer with defaults (pixels = w*h, bright=0,
  contrast=0, rev=1, parent `-`, tag `-`, font 12, shape `-`).
  Errors: `ERR BADARGS`, `ERR BADID`, `ERR RANGE`, `ERR DUP`.
- `CROP id x y cw ch` — keep rectangle (x,y,cw,ch) must lie inside 0..w,0..h and
  cw,ch >= 1; sets w=cw,h=ch, pixels = pixels * (cw*ch) / (w_old*h_old)
  (integer floor, non-negative), rev += 1, parent = previous id string (set to
  `id@revold`, rev-old suffix only when rev > 1 else `-`). Errors: `ERR NOENT`,
  `ERR RANGE`.
- `RESIZE id nw nh` — new dims 1..4096; pixels scaled as crop does; rev += 1.
- `ROTATE id deg` — deg in {0,90,180,270}; swaps w/h for 90/270; pixels kept;
  rev += 1; stores `angle` (last rotation) in layer. Errors `ERR RANGE`.
- `ADJUST id field delta` — field in {bright,contrast}; clamp to -100..100
  (clamped, never errors on clamp); rev += 1; pixels += (delta * w) / 8 floor
  on non-negative scale with sign handled explicitly. Errors `ERR NOENT`,
  `ERR BADARGS`, `ERR RANGE` (delta outside -100..100).
- `ANNOTATE id tag font shape` — tag/shape tokens must be <=12 chars and not
  `-`; font 1..99; rev += 1. Errors `ERR BADARGS`, `ERR RANGE`.
- `FILTER id kind` — kind in {sharpen,blur,sepia,invert}; affects pixels:
  sharpen: pixels += pixels/10 + 1; blur: pixels = pixels/3; sepia:
  pixels = pixels*3/2; invert: pixels = w*h*100 - pixels (floor at 0).
  rev += 1. Errors `ERR NOENT`, `ERR BADARGS`.
- `UNDO` — pop last snapshot and restore it; `ERR EMPTY` if empty.
- `SHOW id` — one row: `SHOW id w h bright contrast pixels rev parent tag font shape angle`.
- `QUERY tag prefix` — tag `-` means all tags; prefix is literal id/tag prefix;
  emits `QUERY n` then one row per matching layer sorted by id ascending:
  `row id w h pixels rev tag`.
- `RANK k` — top-k by score descending; score = pixels * (100 - |bright|) +
  contrast * 7 (integer). Ties: higher pixels, then lower id lexicographic.
  Emits `RANK n` then `row id score pixels`. If k <= 0 -> `RANK 0`.
- `STATS` — emits `STATS n total_w total_h mean_pixels median_pixels max_pixels
  min_pixels mean_bright mean_contrast` (all integer floor division on
  non-negative magnitudes, signed means handled explicitly with abs/floor and
  sign restored). Empty store -> `STATS 0 0 0 0 0 0 0 0 0`.

## Determinism
Integers only, no clocks, no randomness, no file I/O, no network. Invalid input
prints `ERR <CODE>` on stdout and keeps exit code 0.
