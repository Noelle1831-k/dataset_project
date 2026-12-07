# GraphicBuilder CLI

A line-oriented vector scene engine. Every command is one line; blank lines are ignored.
EOF or QUIT ends the process with status 0. Integers use strict decimal syntax.

## Commands
- `ADD id layer x y w h color opacity` creates a rectangle. id>0, layer 0..9,
  x,y in [-1000000,1000000], w,h in [1,1000000], color 0..255, opacity 1..1000.
- `SET id x y w h color opacity` updates geometry/style while preserving layer.
- `DEL id` removes one shape.
- `UNDO` reverses the last successful mutation.
- `LIST layer` prints `COUNT n` then shapes ordered by id; layer -1 selects all.
- `TOP n` prints the n largest shapes, ordered by area descending then id ascending.
- `STATS` prints count, total area, union bounding box, and floor mean opacity.

## Output
A shape line is `SHAPE id layer x y w h color opacity area`.
A ranking line is `RANK position id area`.
Stats line: `STATS count total_area bbox_x bbox_y bbox_w bbox_h mean_opacity`.
Errors print `ERR SYNTAX`, `ERR DOMAIN`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR UNKNOWN`, or `ERR EMPTY`.
