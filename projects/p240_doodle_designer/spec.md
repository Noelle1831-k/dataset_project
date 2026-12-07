# Doodle Designer CLI Specification

Pure stdin -> stdout line protocol. Blank lines are ignored; `QUIT` and EOF exit 0.
A line splits on spaces/tabs. Commands are case-sensitive uppercase.

## State
A canvas of width W and height H, an ordered stack of layers (index 0 is bottom),
strokes, and a bounded undo history. `SETUP` resets everything. Successful
mutations push a snapshot (maximum 64 snapshots; oldest is discarded).

## Commands
- `SETUP <w> <h>`: create canvas, 1..10000 each. Ids in examples are positive integers.
- `LAYER ADD <id> <name>`: append a layer at the top. Id must be new.
- `LAYER MOVE <id> <pos>`: move layer to 1-based absolute position, 1..layer count.
- `LAYER DROP <id>`: remove a layer and every stroke belonging to it.
- `DRAW <sid> <lid> <x1> <y1> <x2> <y2> <width> <opacity> <color>`:
  insert or replace a stroke. Coordinates are 0..W-1 / 0..H-1. Width is 1..64,
  opacity is 0..10000 basis points, color is `#RRGGBB` (digits may be lower case,
  output canonical upper case). The stroke covers the inclusive bounding box of
  the two endpoints: `area=(abs(x2-x1)+1)*(abs(y2-y1)+1)` and
  `ink=area*width*opacity//10000`.
- `ERASE <sid>`: delete a stroke, keeping its layer.
- `UNDO`: restore the latest snapshot; `ERR EMPTY_HISTORY` when none exists.

## Queries
- `QUERY GET <sid>` -> `STROKE id layer=.. x1=.. y1=.. x2=.. y2=.. width=.. opacity=.. color=..#RRGGBB ink=..`
- `QUERY LAYER <lid>` -> `LAYER id name pos` then strokes on it sorted by stroke id.
- `QUERY LIST` -> `LAYERS n`, then each layer as `L id pos name`, then
  `STROKES n`, then all strokes sorted by layer position and then stroke id.
- `QUERY TOP <k>` -> `TOP k actual`, then `RANK r id ink`, ranked by ink descending,
  then stroke id ascending. k is 1..1000.
- `QUERY STATS` -> `STATS layers=n strokes=n ink=total mean=floor total/n median=m min=x max=x undo=depth`.
  Median is the lower median of ascending ink values. Empty values are zero.
- `QUERY HIST <n>` -> `HIST n c0 .. c(n-1)`, n is 1..32. A stroke with ink `v`
  and maximum ink `m` falls in bucket `v*n//(m+1)`; when `m=0` all are bucket 0.

## Errors
Errors print `ERR <CODE>` and processing continues. `ARGS` bad token count,
`INT` malformed integer, `RANGE` numeric domain, `LAYER` unknown/duplicate layer,
`STROKE` unknown stroke, `COLOR` bad color, `EMPTY_HISTORY`, `CMD` unknown command.
Unknown query kinds print `ERR CMD`.
