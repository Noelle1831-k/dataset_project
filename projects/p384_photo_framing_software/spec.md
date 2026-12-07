# p384_photo_framing_software — Symbolic Photo Framing Engine

## Protocol
- stdin -> stdout, one command per line, whitespace separated tokens.
- Blank / whitespace-only lines are ignored. `QUIT` or EOF exits 0.
- Every accepted or rejected command prints exactly one line. Errors print `ERR <CODE>` and exit code stays 0.

## Model
A *canvas* is a photo surface with `width` x `height` cells and a `bg` style tag.
A *frame* is a decorative overlay placed on the canvas:
  `id` (auto-increment positive int), `style` (classic|modern|artistic|none), `x`,`y` (top-left, may be negative),
  `w`,`h` (frame outer size), `border` (integer thickness >= 0), `effect` (none|glow|shadow|vignette).
Frames are stored in creation order; id is the stable tie-break key.

## Commands

1. `CREATE <w> <h> <bg>` — create canvas. `1 <= w,h <= 100000`. `bg` is a lowercase token (a-z, <=16 chars).
   Replaces canvas and clears all frames + history. Prints `OK CANVAS <w> <h> <bg> 0`.
   Errors: `ERR ARG` (bad arity/type/range), `ERR BG`.

2. `FRAME <style> <x> <y> <w> <h> <border> <effect>` — add frame with auto id.
   style in {classic,modern,artistic}. `1<=w,h<=100000`, `0<=border<=1000`, x,y in [-100000,100000].
   effect in {none,glow,shadow,vignette}. Frame must fit fully inside canvas after border:
   requires `x>=0 && y>=0 && x+w<=canvas_w && y+h<=canvas_h`.
   Errors: `ERR NO_CANVAS`, `ERR ARG`, `ERR STYLE`, `ERR EFFECT`, `ERR BOUNDS`.
   Prints `OK FRAME <id>`.

3. `MOVE <id> <dx> <dy>` — translate frame. dx,dy in [-100000,100000]. Bounds re-checked.
   Errors: `ERR ARG`, `ERR NOTFOUND`, `ERR BOUNDS`. Prints `OK MOVE <id> <x> <y>`.

4. `RESIZE <id> <w> <h>` — set outer size, bounds re-checked against canvas.
   `1<=w,h<=100000`. Errors: `ERR ARG`, `ERR NOTFOUND`, `ERR BOUNDS`. Prints `OK RESIZE <id> <w> <h>`.

5. `EFFECT <id> <effect>` — change effect tag. Errors: `ERR ARG`, `ERR NOTFOUND`, `ERR EFFECT`.
   Prints `OK EFFECT <id> <effect>`.

6. `DELETE <id>` — remove frame (records undoable action).
   Errors: `ERR ARG`, `ERR NOTFOUND`. Prints `OK DELETE <id>`.

7. `UNDO` — roll back the most recent state transition (FRAME/MOVE/RESIZE/EFFECT/DELETE).
   `CREATE` is not undoable (it resets history). Prints `OK UNDO <kind> <id>` where kind is the
   original command name in lowercase. Empty stack -> `ERR NO_UNDO`.

8. `LIST <sortkey> <style|*> <minborder>` — list frames matching style filter and `border >= minborder`.
   sortkey in {id, x, y, area, border}; default ascending, secondary key always ascending id.
   Prints `OK LIST <count>` then one line per frame: `<id> <style> <x> <y> <w> <h> <border> <effect>`.
   Errors: `ERR ARG`, `ERR SORT`.

9. `STATS` — aggregate over current frames. If no canvas -> `ERR NO_CANVAS`.
   Prints:
   ```
   OK STATS <count> <total_area> <covered_bp> <mean_area> <median_area> <max_border> <styles>
   ```
   - total_area = sum(w*h) over frames
   - covered_bp = floor(total_area * 10000 / (canvas_w*canvas_h)) capped at 10000
   - mean_area = floor(total_area / count), count==0 -> 0
   - median_area = lower median (sorted areas, index (count-1)//2), count==0 -> 0
   - max_border = max border, count==0 -> 0
   - styles = comma list of `style:count` in ascending style name, or `-` when count==0.
   Prints `OK STATS ...` single line only.

## Determinism
All arithmetic is exact integer. No floats, no clock, no RNG. Tie-break is ascending id.
Negative coordinates are never divided; covered_bp uses only non-negative integers.
