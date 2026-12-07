# Color Link Puzzle — Model-B CLI Spec

Pure stdin/stdout, deterministic, integer-only. Blank lines are ignored; `EXIT`, `QUIT`
or EOF terminate with status 0. Errors print one `ERR <CODE>` line and keep the session
alive. Commands are case-insensitive; duplicate/unknown keys are rejected.

## Commands

- `INIT [rows=6] [cols=6] [level=1] [colors=3]`
  - rows/cols 4..8, level 1..5, colors 2..4. Restarts the board; emits
    `INIT rows= cols= level= colors= moves= target=`.
- `LINK r1= c1= r2= c2=` (1-based coordinates)
  - Joins two orthogonally adjacent non-empty cells of one color. The whole
    4-neighbour colour component is cleared. Emits a `LINK` summary, then optional
    `ALERT` lines for combo 3+, target crossing, and exhausted moves.
- `UNDO [n=1]`
  - Replays the journal backwards for exactly `n` links; fails with `ERR EMPTY`
    when the requested depth is unavailable.
- `QUERY [id=C#] [color=#] [min_size=#] [sort=id|score|size|color] [limit=#]`
  - Filters the chain registry and applies a deterministic multi-key top-K sort.
- `EVAL`
  - Emits score/target status and integer rollups (count, mean, median, p90, spread,
    outliers, best chain).
- `STATE`
  - Emits counters and every board row as `ROW r=# cells=c,c,...` (0 = cleared).
- `EXIT` / `QUIT`
  - No arguments; exits 0.

## Errors

`SYNTAX`, `ARG`, `BOUNDS`, `STATE`, `COLOR`, `ADJ`, `LIMIT`, `EMPTY`, `NOT_FOUND`.
All arithmetic is non-negative integer floor arithmetic. No clocks, RNG, files or
graphics are used.
