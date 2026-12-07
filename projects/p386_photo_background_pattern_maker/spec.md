# Photo Background Pattern Maker (p386)

Pure stdin -> stdout line protocol engine. Whitespace separated tokens, blank
lines ignored, `QUIT` or EOF exits with code 0. Every failure prints exactly
`ERR <CODE>` on stdout and keeps the process alive.

## State

A canvas `W x H` plus at most 32 pattern layers and 128 shape elements.
A layer owns a motif of `size` px repeated with a `repeat` px gap (style is
purely descriptive). Elements are axis aligned rectangles drawn on top of one
layer, so they occlude (subtract from) that layer's visible area.
A layer's net area is `max(0, pattern_area - union(element_areas))`.
Its weighted score is `net_area * opacity / 10000` using integer floor.

## Commands

- `INIT w h` -> `OK INIT w h`; 1 <= w,h <= 4096; resets all state/history.
- `LAYER id style color size opacity repeat` -> `OK LAYER id net_area`
  id 1..9999, style in {grid,dots,stripes,checker,weave}, color 1..16
  alphanumeric/`#` chars, size 1..64, opacity 0..10000, repeat 1..16.
  Planar pattern coverage is computed analytically per axis:
  period = size + repeat; full = extent / period; rem = extent % period;
  coverage = full*size + min(rem, size), area = covX*covY.
- `ELEM id layer x y w h` -> `OK ELEM id`; id 1..99999, layer must exist,
  0 <= x,y, 1 <= w,h, and x+w <= W, y+h <= H.
- `MOVE id x y` -> `OK MOVE id`; same geometry rule, keeps width/height.
- `DEL kind id` -> `OK DEL kind id removed`; kind is `layer` or `elem`;
  deleting a layer cascades its elements (`removed` counts them).
- `RANK k` -> one `RANK pos id score net_area` line per layer, at most k.
  Order: score descending, opacity descending, id ascending. `ERR EMPTY`
  when no layers exist.
- `REPORT` -> single line
  `REPORT w=.. h=.. layers=.. elems=.. area=.. mean=.. median=.. maxw=.. styles=.. digest=..`
  mean/median use layer scores, area is the sum of net areas, maxw is the
  widest element (0 when none), styles counts distinct used styles.
- `UNDO` -> `OK UNDO <label>` where label is `LAYER id`, `ELEM id`,
  `MOVE id`, `DEL ELEM id` or `DEL LAYER id`; `ERR EMPTY` when nothing
  can be rolled back. History keeps at most 64 actions.

## Errors

`ERR SYNTAX` unknown command or extra tokens, `ERR ARG` malformed token,
`ERR RANGE` numeric domain violation, `ERR STATE` command needs a canvas,
`ERR DUP` duplicate id, `ERR NOENT` unknown id, `ERR FULL` capacity,
`ERR EMPTY` empty ranking/undo stack. Failed commands never push undo.
