# Photo Mosaic Maker

A zero-based integer grid represents a mosaic canvas.  Source tiles are symbolic
images with an 8-bit color, pixel dimensions and a focus weight.  Placing a tile
scales its footprint by an integer percentage, clips it to the canvas and writes
one colored cell per covered pixel.  The engine is deterministic and uses only
stdin/stdout.

## Commands

- `CANVAS w h [style]` - reset to an empty canvas. `w,h` are 1..96. Style is
  `0` normal, `1` invert (`255-color`) or `2` dim (`color/2`). Default style 0.
- `TILE id color w h focus` - create or update a source tile. Color 0..255,
  dimensions 1..32, focus 0..100. IDs match `[A-Za-z][A-Za-z0-9_]{0,15}`.
- `PLACE id x y scale` - stamp a tile with top-left `x,y` (may be negative for
  clipping). `scale` is 25..400 percent; scaled span is
  `max(1, dimension*scale/100)`. Existing cells are overwritten. Outputs the
  clipped bounding box and covered area.
- `ERASE x1 y1 x2 y2` - clear an inclusive rectangle to background. All bounds
  must lie inside the canvas and `x1<=x2`, `y1<=y2`.
- `UNDO [steps]` - restore the last `steps` successful canvas mutations
  (default 1). Tile definitions are not part of canvas undo.
- `RANK k` - rank the `k` most-covered tiles by area descending, then focus
  descending, then ID ascending. `share_bp` is floor(10000*area/covered).
- `STATS` - integer canvas statistics: cells, covered, coverage basis points,
  used tiles, floor mean color, lower-median color, dominant color (lowest color
  wins ties), and active style.

Blank lines and lines beginning with `#` are ignored. `QUIT` and end-of-file
exit successfully. Every invalid command prints one `ERR CODE` line and leaves
the state unchanged unless explicitly documented. All arithmetic is integer.
