# Data Predictor CLI

## Model

Each record is `(id, x1, x2, y)` where `id` is a positive integer and the
features/target are integers in `[-100000, 100000]`. `PREDICT` performs a
deterministic k-nearest-neighbor regression over squared Euclidean distance in
the `(x1, x2)` plane. Neighbor distance is `dx*dx + dy*dy`, where `dx` and `dy`
are the feature differences. Ranking is by ascending distance, then ascending
id. The prediction is the lower median of the targets of the selected
neighbors, so it is always an integer. If fewer than `k` records exist, every
record is used.

## Protocol

Input is a whitespace-tokenized line protocol on stdin. Blank lines are ignored.
Output is one line per non-blank input line. `QUIT` and EOF terminate with exit
code 0. Invalid input prints an `ERR <CODE>` line and processing continues.

## Commands

- `ADD <id> <x1> <x2> <y>`: insert a unique record; prints `OK`.
- `UPDATE <id> <x1> <x2> <y>`: replace an existing record; prints `OK`.
- `DEL <id>`: remove an existing record; prints `OK`.
- `UNDO`: revert the latest successful ADD, UPDATE, or DEL; prints `OK`.
- `QUERY <minY> <maxY>`: print `OK n=<count> ids=<id> <id> ...`, inclusive,
  sorted by ascending id; no ids when empty.
- `PREDICT <k> <x1> <x2>`: print `OK pred=<value> n=<used> ids=<ranked ids>`
  using `1 <= k <= 1000`; the id list is space separated.
- `STATS`: print `OK count=<n> mean_x1=<a> mean_x2=<b> mean_y=<c>
  median_y=<d> min_y=<e> max_y=<f>`; for an empty store print `OK count=0`.
- `QUIT`: terminate without output.

## Determinism and error codes

All arithmetic is signed 64-bit integer arithmetic. Mean values use
mathematical floor division, implemented identically in every language.
Errors are `ERR ARGS` (wrong token count), `ERR INT` (malformed or out-of-range
integer), `ERR DUP` (duplicate id), `ERR ID` (unknown id), `ERR RANGE` (minY >
maxY), `ERR K` (k outside 1..1000), `ERR EMPTY` (prediction with no data),
`ERR HISTORY` (undo with no history), `ERR CAP` (capacity exceeded), and
`ERR CMD` (unknown command). Every error leaves state unchanged.
