# PaintPal — deterministic layered paint workspace

PaintPal is a line-oriented, integer-only graphics state engine. Each line is a
command; blank lines are ignored. `EOF` and `QUIT` terminate with status 0.
Successful commands print one or more result lines. Every invalid command prints
one `ERR <CODE>` line and leaves the workspace unchanged.

## Commands

### `NEW <width> <height>`
Create or replace the canvas, removing all strokes and undo history.
`1 <= width,height <= 10000`. Output `OK NEW <width> <height>`.

### `STROKE <id> <layer> <x> <y> <w> <h> <color> <brush> <size> <opacity> <blend>`
Add a rectangular stroke. IDs are unique case-sensitive tokens of 1..24
alphanumeric/underscore characters. Layers are `0..31`; coordinates are
`0..10000`; dimensions are `1..10000`; color is `#RRGGBB`; brush is one of
`PENCIL`, `AIRBRUSH`, `MARKER`, `SPRAY`; size is `1..200`; opacity is `0..100`;
blend is one of `NORMAL`, `MULTIPLY`, `SCREEN`, `OVERLAY`.
Output `OK STROKE <id>`. A duplicate ID is `ERR DUPLICATE`.

### `MODIFY <id> <field> <value>`
Change one field of an existing stroke. Fields: `layer`, `x`, `y`, `w`, `h`,
`color`, `brush`, `size`, `opacity`, `blend`. Values use the same validation as
`STROKE`. Output `OK MODIFY <id>`. A no-op is accepted and does not add an undo
entry.

### `DELETE <id>`
Remove a stroke and record the inverse. Output `OK DELETE <id>`.

### `UNDO`
Roll back the most recent non-no-op STROKE, MODIFY, or DELETE. It prints
`OK UNDO ADD <id>`, `OK UNDO UPDATE <id>`, or `OK UNDO DELETE <id>`.
With no history, output `ERR EMPTY`.

### `QUERY LIST <layer|ALL> <blend|ALL> <minOpacity> <maxOpacity>`
Print the matching stroke count, then one row per ID in ascending byte order:
`<id> <layer> <x> <y> <w> <h> <color> <brush> <size> <opacity> <blend>`.
Opacity bounds are inclusive and must satisfy `0 <= min <= max <= 100`.

### `QUERY TOP <metric> <k> <layer|ALL>`
Rank strokes by `area`, `weight`, `opacity`, or `size`. `area` is the clipped
rectangle area; `weight` is clipped area times opacity. Results are sorted by
metric descending, then ID ascending. Print `k` or the available count, then
`<rank> <id> <metricValue>` rows (rank starts at 1). `1 <= k <= 100`.

### `STATS`
Print exactly:
```
count N
area TOTAL
weight TOTAL
opacity_avg FLOOR_MEAN
size_median INTEGER_MEDIAN
layers K
layer <layer> <count> <area> <weight>       (ascending layer)
blends K
blend <blend> <count> <area> <weight>       (lexicographic blend)
top_layer <layer|NONE> <count>
```
The median of an even-sized set is the floor of the two central values' mean.
`top_layer` breaks count ties by the lowest layer number.

## Errors
`ERR SYNTAX`, `ERR UNKNOWN`, `ERR CANVAS`, `ERR ID`, `ERR DUPLICATE`,
`ERR NOTFOUND`, `ERR NUMBER`, `ERR RANGE`, `ERR FIELD`, `ERR VALUE`,
`ERR COLOR`, `ERR EMPTY`. Errors never change state and never change exit code.
