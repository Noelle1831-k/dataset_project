# Photo Collage Frame Maker — symbolic CLI contract

Pure stdin -> stdout line protocol. Blank lines are ignored, `QUIT` and EOF exit 0.
Every state change prints `OK`; every rejection prints `ERR <CODE>` and keeps state unchanged.

## State
- canvas: positive `W,H` (1..4096), cleared by every `CANVAS`.
- images: id -> (w,h), 1..2048, at most 256 entries.
- frames: id -> border thickness 0..64, at most 64 entries.
- placements: id -> (image id, frame id, x, y, w, h), at most 256 entries.
- undo: up to 64 full snapshots pushed before each successful mutation.

## Commands
1. `CANVAS W H` — create/reset canvas, drop all placements.
2. `IMAGE id w h` — register image metadata.
3. `FRAME id border` — register decorative frame thickness.
4. `PLACE pid iid fid x y w h` — insert a framed placement fully inside the canvas.
5. `GEOM pid x y w h` — reposition/resize an existing placement (same bounds rules).
6. `DROP pid` — delete a placement.
7. `UNDO` — restore the most recent snapshot (`ERR E_NO_UNDO` when empty).
8. `LIST` — placements ordered by (y, x, pid): `P pid iid fid x y w h area matte`.
9. `RANK k` — top-k by area descending, pid ascending: `R pid area`.
10. `STATS` — `STATS n images frames canvas_area used free mean max min matte`.

Derived metrics are exact integers: `area = w*h`, `inner = max(0,w-2b)*max(0,h-2b)`,
`matte = area - inner` where `b` is the frame border. `free = max(0, canvas_area - used)`,
`mean = used // n` (0 when n = 0).

## Error codes
`E_ARGS` arity/number format, `E_RANGE` domain bounds, `E_DUP` duplicate id,
`E_LIMIT` capacity, `E_NO_CANVAS`, `E_NO_IMAGE`, `E_NO_FRAME`, `E_NO_PLACEMENT`,
`E_NO_UNDO`, `E_CMD` unknown command.

Validation order: arity -> integer syntax -> value ranges -> canvas -> referenced
image -> referenced frame -> duplicate id -> capacity -> geometric bounds.
