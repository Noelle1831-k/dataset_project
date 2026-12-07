# ColorBlend CLI

A line-oriented, integer-only color gradient engine. Each stop has a unique id,
a position in permille (0..1000), and RGBA channels (0..255). All output is
deterministic and invalid input yields `ERR <CODE>` without terminating.

## State and commands

- `ADD <id> <pos> <r> <g> <b> <a>` creates a stop. Duplicate ids yield `ERR DUP`.
- `SET <id> <p|r|g|b|a> <value>` updates one field. Unknown fields yield
  `ERR FIELD`; absent ids yield `ERR NOTFOUND`.
- `DEL <id>` removes a stop and reports `OK DEL <id>`.
- `UNDO` restores the state before the last successful ADD/SET/DEL and reports
  `OK UNDO <remaining-history-depth>`; empty history yields `ERR EMPTY`.
- `BLEND <pos>` computes RGBA at a permille position. Outside the stop range
  the nearest endpoint is clamped. Exact positions choose the
  lexicographically smallest id. Between distinct positions, linear
  interpolation uses truncation toward zero and per-channel clamping.
- `LIST` prints `OK LIST <count>` and then one `ITEM id pos r g b a` per stop,
  ordered by position ascending, then id ascending.
- `TOP <k>` prints `OK TOP <n>` then `RANK idx id score` rows, with n=min(k,count).
  The score is `(299*r + 587*g + 114*b) * (a + 1) // 256`. Order is score
  descending, then position ascending, then id ascending. k must be 1..50.
- `STATS` prints one `STATS count avg_pos avg_r avg_g avg_b avg_a span brightest`
  line. Averages are floor integer divisions; `brightest` is the TOP-1 id or `-`.

Blank lines are ignored. `QUIT` and EOF exit with status 0. Invalid arity,
invalid integer syntax/range, bad ids, and unknown commands produce
`ERR ARGS`, `ERR RANGE`, `ERR ID`, or `ERR CMD`. History retains at most 128
snapshots, dropping the oldest when full.
