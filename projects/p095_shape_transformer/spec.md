# ShapeTransformer CLI

Line-oriented symbolic geometry editor. Every input line is one command; blank
lines are ignored; `QUIT` or EOF terminates with exit code 0. Invalid commands
print `ERR <CODE>` on stdout and never abort the session.

## Shape model
A shape has `id kind x y w h rot skew area`. Kinds are `rect`, `circle`, and
`tri`. Coordinates and dimensions are non-negative integers. Area is exact:
`rect = w*h`, `tri = (w*h+1)//2`, `circle = (3*w*h)//4`. The initial canvas is
1000x1000. Up to 1000 live shapes may exist.

## Commands
- `CANVAS W H` validates 1..100000 and resets the canvas, shapes, and history.
- `DEF ID KIND X Y W H` creates a shape with rot=0 and skew=0. The bounding box
  must fit inside the canvas.
- `APPLY ID OP ...` transforms one shape:
  - `MOVE DX DY` (signed, -100000..100000)
  - `SCALE PCT` (1..400), dimensions become `max(1, d*pct/100)` with floor
  - `ROTATE DEG` (0, 90, 180, or 270); 90/270 swap width and height
  - `SKEW DELTA` (-50..50), accumulates in -100..100 and expands width by
    `abs(delta)*h/100`
  Every successful transform must keep the bounding box inside the canvas.
- `DELETE ID` removes a live shape.
- `UNDO` reverses the newest mutation, including recreate/restore.
- `QUERY LIST [KIND]`, `QUERY FIND ID`, and
  `QUERY INTERSECT X1 Y1 X2 Y2 [KIND]` list shapes sorted by id. Intersection
  is inclusive on the query rectangle.
- `REPORT STATS` prints aggregate counts and areas. `REPORT RANK K [KIND]`
  ranks by area descending, then id ascending, and prints at most K rows.

Errors: `SYNTAX`, `ARG`, `DUP`, `NOENT`, `BOUNDS`, `FULL`, `EMPTY`.
