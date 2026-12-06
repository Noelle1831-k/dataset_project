# Color Palette Picker — CLI Specification

Pure `stdin` -> `stdout` line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every malformed request prints exactly one `ERR <CODE>` line and exits 0 at the end.

## Colors

A color token is 6 hexadecimal digits with an optional leading `#`. Parsing is
case insensitive. Canonical rendering is lowercase `#rrggbb`.

Luminance is an exact integer: `lum = (299*r + 587*g + 114*b) / 1000` (floor).

## Commands

### `PHOTO <pid> <n> <hex1> ... <hexN>`
Creates a photo record holding `n` pixel colors. `pid` matches `[A-Za-z0-9_]{1,16}`.
`1 <= n <= 64` and exactly `n` color tokens must follow. Duplicate `pid` -> `ERR DUP`.
Prints `OK PHOTO <pid> <n>`.

### `DROP <pid>`
Removes a photo (and its palette). Unknown `pid` -> `ERR MISSING`.
Prints `OK DROP <pid>`.

### `EXTRACT <pid> <k>`
Quantizes colors into 3-bit-per-channel buckets `(r>>5, g>>5, b>>5)`, aggregates
bucket populations, computes the integer channel mean of every bucket, then ranks
buckets by `count` descending and packed bucket index ascending, keeping the top
`k` entries (`1 <= k <= 8`, and `k <= n`). Prints `OK EXTRACT <pid> <m>` where
`m = min(k, n)`. Re-extraction replaces the previous palette.

### `PALETTE <pid>`
Without an extracted palette -> `ERR NOPALETTE`. Otherwise prints
`PALETTE <pid> <m>` followed by one `<hex> <count>` line per entry in ranked order.

### `MATCH <pid> <hex>`
Requires a palette (`ERR NOPALETTE`). Finds the palette entry minimizing the
squared euclidean RGB distance; ties resolve to the lexicographically smaller
canonical hex string. Prints `MATCH <hex> <dist>` where `hex` is the palette color.

### `HARMONY <pid> <scheme>`
Requires a palette. `scheme` is `comp`, `analog` or `triad`; anything else ->
`ERR SCHEME`. The base color is the top-ranked palette entry. Conversion goes
RGB -> HSV (integer degrees / percent / value) and back. Prints
`HARMONY <scheme> 3` then three canonical hex lines:
`comp` = (h,s,v), (h+180,s,v), (h+180,min(100,s+15),v);
`analog` = (h-30,s,v), (h,s,v), (h+30,s,v);
`triad` = (h,s,v), (h+120,s,v), (h+240,s,v).

### `UNDO`
Pops the most recent mutating step (`PHOTO`, `DROP`, `EXTRACT`). With no snapshot
available -> `ERR NO_UNDO`. Prints `OK UNDO`. The undo stack holds at most 64
snapshots.

### `STATS`
Prints `STATS photos=<p> colors=<c> palettes=<x> mean_lum=<m> median_lum=<d>`.
`mean_lum` is `total_lum // colors` (0 when empty). `median_lum` is the middle
element for odd counts and the floor average of the two middle elements for even
counts (0 when empty).

## Error codes

`ERR CMD` unknown verb, `ERR ARG` wrong arity, `ERR ID` invalid photo id,
`ERR HEX` invalid color token, `ERR RANGE` out-of-range integer, `ERR DUP`
duplicate photo, `ERR MISSING` unknown photo, `ERR NOPALETTE` palette absent,
`ERR SCHEME` bad harmony scheme, `ERR NO_UNDO` empty undo stack.
