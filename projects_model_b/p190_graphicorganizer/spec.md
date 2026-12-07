# GraphicOrganizer — Model B Specification

A pure stdin/stdout deterministic organizer for graphic elements placed on a grid canvas.
Every line is one command; blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with code 0.
Errors print exactly one `ERR <CODE>` line and leave committed state unchanged.

## Canvas and elements
The canvas bounds are 10000 x 10000 integer units. Grid defaults to `cols=8 rows=6 cell=100 gap=0`.
Elements have a unique `id`, a `kind` in `shape|icon|image|label`, integer `x,y,w,h,layer`,
a `style` in `flat|outline|shadow|accent`, and an optional `label` token (default `none`).
Element rectangles must satisfy `x >= 0`, `y >= 0`, `w >= 1`, `h >= 1`, `x+w <= 10000`,
`y+h <= 10000`, and `0 <= layer <= 99`. Duplicate ids are rejected.

## Commands
- `GRID cols=<1..100> rows=<1..100> cell=<1..500> gap=<0..100>` replace the grid template.
  Reply: `OK GRID cols=<c> rows=<r> cell=<s> gap=<g>`.
- `ADD id=<id> kind=<kind> x=<n> y=<n> w=<n> h=<n> layer=<n> style=<style> [label=<word>]`
  Add one element. Reply: `OK ADD id=<id>`.
- `UPDATE id=<id> [x=<n>] [y=<n>] [w=<n>] [h=<n>] [layer=<n>] [style=<style>] [label=<word>]`
  Apply one or more changes. Reply: `OK UPDATE id=<id>`.
- `REMOVE id=<id>` delete an element. Reply: `OK REMOVE id=<id>`.
- `ROLLBACK [steps=<1..64>]` (default 1) restore the state before the last N successful
  mutations. Fewer recorded snapshots than requested yields `ERR EMPTY` and no change.
  Reply: `OK ROLLBACK applied=<n> depth=<remaining>`.
- `FILTER [kind=<kind>] [style=<style>] [layer=<n>] [minx=<n>] [maxx=<n>]
  [sort=id|x|y|area|layer] [order=asc|desc] [limit=<0..1000>]`
  Print matching elements as `ELEM id=.. kind=.. x=.. y=.. w=.. h=.. layer=.. style=.. label=.. area=..`.
  Default sort is id ascending; numeric sorts break ties by id ascending.
  No matches print `NONE`.
- `STATS` print `COUNT`, `AREA`, fixed `KIND` counters, sorted `LAYER` counters, `GRID`,
  and up to five `TOP` rows by area descending then id ascending.

## Error codes
`SYNTAX` malformed line or duplicate key; `ARG` bad type, range, or unknown field;
`BOUNDS` rectangle outside canvas; `DUP` duplicate id; `NOT_FOUND` missing id;
`EMPTY` rollback beyond history; `UNKNOWN` unknown command.
