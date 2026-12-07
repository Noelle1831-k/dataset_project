# Collage Frame Engine

Pure stdin/stdout, one command per line, blank lines ignored, `EXIT`/`QUIT` stops with code 0.
All failures print `ERR CODE` and processing continues. Coordinates use a virtual 12000x12000 canvas.

## Frames and geometry
Frame borders: NONE=0, OAK=8, GOLD=12, FILM=16, LINEN=20 pixels.
`scaled = ceil(native * scale_bp / 10000)`, then add both borders; rotations 90/270 swap outer dimensions.
Visible area clips the outer rectangle against the canvas. Scales are basis points, 10000 = 100%.

## Commands
- `REGISTER id width height frame`: width/height 1..4000; id `[A-Za-z0-9_-]{1,16}`; max 128 entries.
- `PLACE id x y scale_bp layer`: unplaced only; x/y -12000..12000; scale 1000..20000; layer 0..9.
- `UPDATE id field=value ...`: fields frame, scale, layer, x, y, rotation; rotation in 0/90/180/270; placement fields need a placed photo.
- `REMOVE id`: deletes the current entry.
- `FILTER [placed=0|1] [frame=STYLE] [layer=n] [min_scale=n] [max_scale=n] [sort=id|area|scale|layer] [order=asc|desc] [limit=n]`.
- `ROLLBACK n`: restore state before the last n successful mutations; n must be 1..history depth.
- `REPORT`: item/placement rollups, coverage basis points, mean/median/p90 scale, outliers, top visible area, frame histogram.

Tie-breaks always use ascending id after the requested primary sort order. Updates validate every field atomically.
