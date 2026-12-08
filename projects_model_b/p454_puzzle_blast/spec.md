# Puzzle Blast - deterministic stdin/stdout contract

Commands are case-insensitive; blank lines are ignored. Every response is one or more
uppercase records. Invalid input prints `ERR <CODE>` and the process stays alive with exit
code 0. `EXIT` or `QUIT` stops with code 0.

- `INIT <w> <h> <colors> <seed>`: 4 <= w,h <= 10; 3 <= colors <= 5; seed 0..2147483647.
  Builds the board using LCG `rng = (rng*1103515245+12345) & 0x7fffffff`;
  each cell is `rng % colors + 1`. Resets score, moves, journal and counters.
  Output `OK INIT w=.. h=.. colors=.. seed=.. score=0 level=1`.
- `SWAP <x1> <y1> <x2> <y2>`: requires INIT, in-bounds adjacent orthogonal cells.
  Swaps, then resolves all horizontal/vertical runs of 3+; a swap with no match is
  restored and prints `ERR NO_MATCH` (no journal entry). One successful swap saves its
  pre-move snapshot. Score gain per cascade is `removed*10 + (cascade-1)*5`.
  Output `OK SWAP cleared=.. cascades=.. gain=.. score=.. level=..`.
- `UNDO`: restores the latest pre-swap snapshot; prints `ERR NO_HISTORY` if empty.
  Output `OK UNDO score=.. moves=.. level=..`.
- `STATE`: `STATE score=.. moves=.. level=.. cells=.. colors=.. rng=..`, then one
  `R<row> <c0>,<c1>,...` record per board row (zero-based).
- `QUERY FILTER <color>`: `FILTER color=.. count=.. pct=.. cleared=..`
  (`pct` is integer basis points count*10000/(w*h)).
- `QUERY CELL <x> <y>`: `CELL x=.. y=.. color=..`.
- `QUERY RANK <k>`: `RANK k=..` then `RANKROW pos=.. color=.. cleared=..` sorted by
  cleared descending then color ascending, at most k rows.
- `REPORT`: `REPORT score=.. moves=.. level=.. total=.. max_cascade=.. avg=..
  median=.. best=.. top_color=.. top_cleared=..`
  Gains are per successful move; median is lower-middle integer for even counts.
- Errors: `ERR CMD`, `ERR ARGS`, `ERR BOUNDS`, `ERR NOT_ADJACENT`, `ERR SAME_CELL`,
  `ERR STATE`, `ERR NO_MATCH`, `ERR NO_HISTORY`.

`level = score // 500 + 1`. All arithmetic is integer and every tie-break is explicit.
