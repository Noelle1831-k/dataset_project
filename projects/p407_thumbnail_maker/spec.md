# p407_thumbnail_maker — headless Thumbnail Maker

Line protocol: one command per line; blank lines ignored; `QUIT` prints `BYE` and exits 0; EOF exits 0.
Assets hold a canvas, up to 8 layers, applied filters, export counters and an undo stack.

## Commands
- `CREATE id width height #RRGGBB` — id 1..15 chars [A-Za-z0-9_-], dimensions 1..256, unique; max 12 assets.
- `ADD id text|shape x y w h #RRGGBB [label]` — layer must fit canvas, max 8. Text needs a 1..16 char label; shape forbids label.
- `FILTER id grayscale|warm|cool|bright|contrast|vintage` — tonal transform of canvas and layers.
- `REMOVE id [layerIndex]` — remove one layer, or the whole asset when no index is given.
- `EXPORT id png|jpg|webp` — rasterize a 32x32 preview, run-length encode it, return bytes and checksum.
- `QUERY rank k [format]` / `QUERY list [format]` / `QUERY stats` — filtered ranking, listing and aggregates.
- `UNDO n` — restore up to n prior state-changing commands.

All failures print `ERR <CODE>` and continue. Codes: SYNTAX, RANGE, ID, DUP, LIMIT, TYPE, COLOR, FORMAT, NOTFOUND, BOUNDS, INDEX, UNDO_EMPTY.
