# ShapeMaster Model-B Spec

## Protocol
Pure stdin to stdout. One response per non-blank input line. `EXIT`/`QUIT` or EOF terminates with code 0. Errors are `ERR <CODE>` and processing continues.

## Shapes
Fields: `id` (1..12 ASCII letters/digits/underscore), `kind` in RECT, CIRCLE, TRI, POLY; integer `x,y` in -10000..10000; `w,h` in 1..10000; `layer` in 0..9; `tint` in RED, BLUE, GREEN, GOLD, GRAY.

Integer-grid area estimates: RECT=w*h, TRI=(w*h)//2, CIRCLE=(3*w*h)//4, POLY=(4*w*h)//5.

## Commands
- `DEFINE id=A kind=RECT [x=0] [y=0] w=40 h=20 [layer=0] [tint=GRAY]`
- `UPDATE id=A [kind=..] [x=..] [y=..] [w=..] [h=..] [layer=..] [tint=..]` (at least one field)
- `REMOVE id=A`
- `ROLLBACK steps=N` restores an earlier revision, 1..current revision.
- `FILTER [kind=..] [layer=..] [tint=..] [min_area=..] [max_area=..] [min_w=..] [max_w=..] [sort=id|area|layer] [limit=1..1000]`
- `REPORT` global area rollup.
- `EXIT` (also QUIT).

Sorting: id ascending; area and layer descending with id ascending tie-break. FILTER prints `OK FILTER count=N ids=<comma-list or ->`.

## Error codes
SYNTAX, UNKNOWN_CMD, BAD_ARG, RANGE, DUP_ID, NOT_FOUND, EMPTY. Every error has exit code 0.
