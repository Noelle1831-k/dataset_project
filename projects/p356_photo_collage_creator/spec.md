# Photo Collage Creator -- symbolic CLI specification

The engine reads whitespace-separated text commands from standard input, one
command per line. Blank lines are ignored. `QUIT` (alone) or end of input exits
with status 0. All arithmetic is exact non-negative integer arithmetic.

## State

A collage has a canvas `W H` and a background colour `BG` (integer 0..16777215).
At most 256 image tiles may exist. Every tile is identified by a positive
integer ID and stores `X Y W H ROT BORDER`. `X,Y` locate the tile's outer
top-left corner. A tile's *effective* footprint is:

```
rw = W if ROT % 180 == 0 else H
rh = H if ROT % 180 == 0 else W
EW = rw + 2 * BORDER
EH = rh + 2 * BORDER
AREA = EW * EH
```

The footprint must lie completely inside the canvas. Tiles are listed in
ascending ID order unless ranking says otherwise.

## Commands

- `RESET W H BG` -- replace the collage with an empty canvas and discard history.
- `PLACE ID X Y W H ROT BORDER` -- create a tile, or replace all fields of the
  tile with that ID if it already exists.
- `REMOVE ID` -- delete an existing tile.
- `UNDO` -- revert the most recent successful PLACE or REMOVE.
- `SHOW ID` -- print one tile.
- `SHOW ALL [MIN_AREA]` -- list tiles, optionally filtered by `AREA >= MIN_AREA`.
- `TOP K [MIN_AREA]` -- print at most K tiles ranked by `AREA` descending, then
  ID ascending, optionally filtered by `AREA >= MIN_AREA`.
- `STATS` -- print collage aggregates.

Commands before a successful `RESET` produce `ERR NO_CANVAS`.

## Output grammar

```
OK RESET W H BG
OK PLACE ID NEW|UPDATE
OK REMOVE ID
OK UNDO RESET|PLACE|REMOVE [ID]
ITEM ID X Y W H ROT BORDER EW EH AREA
LIST COUNT
RANK POSITION ID AREA EW EH
TOP COUNT
STATS COUNT TOTAL_AREA CANVAS_AREA COVERAGE_BPS OVERLAP MINX MINY MAXX MAXY MEAN MEDIAN
ERR <CODE>
```

`TOP` is followed by exactly `COUNT` ranked rows. `SHOW ALL` is followed by
exactly `COUNT` item rows. With zero matching tiles the header is `TOP 0` or
`LIST 0` and no rows follow.

`STATS` emits eleven fields after the command (all zeros for an empty collage):
count, sum of tile areas, canvas area, floor(10000*sum/canvas_area), sum of
pairwise rectangle-intersection areas, bounding-box min/max coordinates, floor
mean tile area, and integer median tile area (even counts use the floor of the
two middle values).

## Validation

IDs: 1..999999. Canvas: 1..100000 each side. Colour: 0..16777215.
Coordinates: 0..100000. Stored width/height: 1..20000. Rotation: 0..359 and a
multiple of 90. Border: 0..64. `K`: 0..256. `MIN_AREA`: 0..1000000000.
Malformed token counts/types -> `ERR ARG`; out-of-domain values -> `ERR RANGE`;
tile footprint outside canvas -> `ERR BOUNDS`; absent ID -> `ERR NOT_FOUND`;
capacity -> `ERR CAPACITY`; empty undo stack -> `ERR NO_HISTORY`; unknown
command -> `ERR UNKNOWN_COMMAND`.

All errors are printed to standard output and do not terminate the session.
