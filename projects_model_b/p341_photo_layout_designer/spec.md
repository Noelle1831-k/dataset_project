# p341_photo_layout_designer — Model-B Specification

Deterministic, integer-only composition engine for photo layouts. Pure `stdin` -> `stdout`,
one response per input line, no wall clock, no randomness, no files, no network.

## Domain model

- **Layout**: identifier (1..16 chars, `[A-Za-z0-9_]`), canvas `width`/`height` in `1..8192`.
  Each layout owns a table of frames keyed by `photo` id.
- **Frame**: `photo` id, origin `x`,`y` in `0..8191`, size `w`,`h` in `1..8192`,
  `border` in `0..64` px, `zorder` in `0..99` (unique inside a layout).
- All areas, perimeters and ratios are exact integers. Ratios are basis points floored:
  `(numerator * 10000) // denominator`. No floating point anywhere.

## Protocol

Commands are case-insensitive verbs; identifiers are case-sensitive; blank lines are ignored.
Unknown verbs, wrong arity, malformed tokens and out-of-range values answer `ERR <CODE>`
and never abort the session. `EXIT` and `QUIT` terminate with status `0` at end of input.

| Command | Arity | Output |
| --- | --- | --- |
| `LAYOUT <layout> <w> <h>` | 3 | `OK LAYOUT <layout> canvas=<w>x<h>` |
| `PLACE <layout> <photo> <x> <y> <w> <h>` | 6 | `OK PLACE ... border=<b> z=<z> area=<a>` |
| `MOVE <layout> <photo> <x> <y>` | 4 | `OK MOVE <layout> <photo> x=<x> y=<y>` |
| `STYLE <layout> <photo> <border> <z>` | 4 | `OK STYLE <layout> <photo> border=<b> z=<z>` |
| `REMOVE <layout> <photo>` | 2 | `OK REMOVE <layout> <photo> frames=<n>` |
| `ROLLBACK <layout>` | 1 | `OK ROLLBACK <layout> frames=<n> action=<kind>` |
| `INSPECT <layout> <photo>` | 2 | `FRAME <layout> <photo> x= y= w= h= border= z= area= center=<cx>,<cy>` |
| `FIT <layout> <k>` | 2 | `FIT <layout> frames=<n> coverage_bps=<v> used_px=<u> free_px=<f>` + `RANK` lines |
| `REPORT <layout>` | 1 | `REPORT <layout> canvas= frames= used_px= coverage_bps= mean_area= median_area= border_px= bordered= hero= small= large=` |
| `EXIT` / `QUIT` | 0 | none, exit `0` |

### Validation order and error codes

`ARG_CHECK -> SYNTAX_OR_ARGS -> RANGE -> EXISTENCE -> DOMAIN_RULE`.

- `ERR SYNTAX` — unrecognised verb.
- `ERR ARGS` — wrong arity, bad identifier, malformed integer (sign, letters, `+5`, `3.5`, >9 digits).
- `ERR RANGE` — numeric value outside its declared window.
- `ERR LAYOUT_EXISTS` — `LAYOUT` on a taken identifier (checked after ranges).
- `ERR LAYOUT_NOT_FOUND` — any other verb addressing an unknown layout.
- `ERR FRAME_NOT_FOUND` — unknown photo id inside a known layout.
- `ERR DUPLICATE` — `PLACE` with a photo id already present (checked before bounds).
- `ERR BOUNDS` — rectangle leaves the canvas: `x+w > W` or `y+h > H`.
- `ERR ZORDER` — depth slot already owned by another frame, or all 100 slots taken on `PLACE`.
- `ERR ROLLBACK_EMPTY` — journal has no snapshot for this layout.

`PLACE` auto-assigns the smallest free depth slot. `MOVE` keeps size, border and depth.
`STYLE` keeps geometry. Frames are immutable records; every mutation journals the
pre-state (capacity 64 per layout, oldest snapshot dropped when saturated).

### Derived metrics

- `used_px = min(sum(frame.area), canvas_area)`, `free_px = canvas_area - used_px`.
- `coverage_bps = used_px * 10000 // canvas_area` (always `0..10000`).
- `mean_area = sum(area) // n`; `median_area` = middle of sorted areas, floored mean of the
  two middles for even counts; `0` when empty.
- `border_px = sum(border * 2 * (w + h))`; `bordered` = frames with `border >= 1`.
- `small` = `area * 2 < mean_area`, `large` = `area > 2 * mean_area` (both `0` when empty).
- `hero` = largest frame by the ranking key, `-` when empty.

### Ranking key (fit top-K leaderboard)

`area` descending, then `border` descending, then `zorder` ascending, then `photo` ascending
(byte-wise). `RANK` indices are 1-based. `k` is `0..50`; `k = 0` prints no rank lines and
`k` larger than the frame count prints every frame.
