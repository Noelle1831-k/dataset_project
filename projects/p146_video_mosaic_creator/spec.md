# Video Mosaic Creator CLI

A mosaic project owns a `rows x cols` grid and a collection of clips. Each clip
occupies one zero-based cell. Playback speed is expressed in basis points:
`10000` is real time, `250` is 0.25x, `40000` is 4x. Effective playback time is
`ceil(duration_ms * 10000 / speed_bp)` using integer arithmetic.

## Commands

- `CREATE <project_id> <rows> <cols>` creates a grid. Rows and columns are in
  `1..8`; ids are 1..24 chars from letters, digits, `_`, and `-`.
- `ADD <project_id> <clip_id> <cell> <duration_ms> <speed_bp>` adds a clip.
  Duration is `100..600000`; speed is `250..40000`; the cell must be free.
- `MOVE <clip_id> <cell>` moves a clip to a free cell.
- `UPDATE <clip_id> <duration_ms> <speed_bp>` changes playback parameters.
- `REMOVE <clip_id>` removes a clip.
- `UNDO` reverts the most recent successful state mutation and prints its kind.
- `QUERY <project_id> [cell|duration|speed <lo> <hi>]` lists matching clips in
  ascending cell order, then prints `END <count>`.
- `RANK <project_id> <k>` lists up to `k` clips by effective duration descending,
  then cell ascending, then id ascending.
- `STATS <project_id>` prints aggregate counts, raw/effective totals, integer
  mean and median, minimum, maximum, and grid coverage in basis points.
- `QUIT` or end of input exits with status 0; blank lines are ignored.

## Output and errors

Successful commands print `OK ...`. Invalid commands print exactly one
`ERR <CODE>` line and never stop the session. Codes: `SYNTAX`, `ARGS`, `RANGE`,
`EXISTS`, `NOT_FOUND`, `OCCUPIED`, `FULL`, `UNDO_EMPTY`.
