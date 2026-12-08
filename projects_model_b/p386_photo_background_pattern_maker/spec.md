# Photo Background Pattern Maker (Model-B)

Pure stdin -> stdout line engine. Blank lines and a final EOF are ignored.
Each command emits zero or more output lines. Invalid input emits one
`ERR <CODE>` line and never terminates the process. Exit code is always 0.
`EXIT` or `QUIT` terminates the session.

## Entities

A canvas is a base image with `id width height tone`. A canvas may receive
one pattern and up to 50 decorative shapes. Scores use integer arithmetic only.

Pattern styles: `dots` (12), `stripes` (25), `grid` (18), `waves` (30),
`chevron` (22). Shape kinds: `circle`, `square`, `triangle`, `star`.

Validation ranges: id length 1..12, first character a-z, remaining
a-z/0-9/_; width/height 1..4096; tone 0..255; scale 1..16; opacity 0..100;
color exactly 6 hexadecimal digits (stored uppercase); shape x/y inside the
canvas; shape size 1..64.

## Commands

- `CREATE id width height tone` -> `OK CREATED id`
- `PATTERN id style scale opacity color` -> `OK PATTERN id`
- `SHAPE id kind x y size` -> `OK SHAPE id count`
- `FILTER tone_min tone_max` -> `COUNT n` then `MATCH id tone pattern score` rows,
  ordered by descending score, then ascending id. `pattern` is `none` when absent.
- `INSPECT id` -> `CANVAS id width height tone`, `PATTERN ...|none`,
  `SHAPES count`, `SCORE score`
- `ROLLBACK steps` -> `OK ROLLBACK n`; restores the last n successful mutations
  (bounded by available history). `ERR NO_HISTORY` if history is empty.
- `REPORT` -> `TOTAL n`, `PATTERNED n`, `AVG_SCORE value`, then up to three
  `TOP rank id score` lines of patterned canvases, or `TOP none`.
- `EXIT` / `QUIT` -> no output, stop.

`AVG_SCORE` is integer floor of the sum of all canvas scores divided by total
canvases (0 when empty). A pattern contributes:
`(tone*2 + luma*2 + opacity*5 + scale*4 + style_bonus*3 + shapes*7) // 2`,
where `luma = (r*3 + g*6 + b*10) // 10`; an unpatterned canvas scores 0.

## Error codes

`SYNTAX` wrong arity or unknown command; `BAD_ID`; `BAD_INT`;
`RANGE` numeric bounds; `BAD_STYLE`; `BAD_COLOR`; `BAD_SHAPE`;
`DUP_ID`; `NOT_FOUND`; `LIMIT`; `NO_HISTORY`.
