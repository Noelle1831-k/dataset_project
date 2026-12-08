# ColorBlend CLI Specification

ColorBlend manages a deterministic registry of gradient color stops. Every
quantity is an integer: opacity and position use basis points in `0..10000`.
The engine reads lines from stdin and writes one canonical line per command.

## Tokens and entities

- `id`: 1..16 characters drawn from `A-Z a-z 0-9 _ -`.
- `color`: exactly `#RRGGBB`, six hexadecimal digits; output is uppercase.
- `opacity`, `position`: decimal integers in `0..10000`.
- `direction`: one of `horizontal`, `vertical`, `diagonal`, `radial`.
- Strength is exact floor arithmetic: `(opacity * (position + 10000)) // 20000`.

## Commands

- `CREATE <id> <color> <opacity> <position> <direction>`
  Adds a stop. Duplicate ids yield `ERR EXISTS`.
- `UPDATE <id> <key>=<value> [<key>=<value> ...]`
  Keys are `color`, `opacity`, `position`, `direction`. At least one key is
  required; repeated keys are invalid; no effective change yields `ERR NOCHANGE`.
- `REMOVE <id>` deletes a stop and records an undo entry.
- `ROLLBACK <n>` replays the last `n` state-changing journal entries in reverse.
  It reports `ROLLBACK applied=<a> remaining=<r>`; if `n` exceeds history all
  entries are undone.
- `FILTER [key=value ...]` selects stops. Supported keys are `minopacity`,
  `maxopacity`, `minposition`, `maxposition`, `direction`, and `color`.
  Bounds are inclusive. Results are ordered by position ascending, opacity
  descending, then id ascending. Output is `FILTER count=<n> ids=<id,...>`.
- `LEADERBOARD <k>` emits the top `k` stops by strength descending, opacity
  descending, then id ascending. Output is `LEADERBOARD count=<n> ids=<...>`.
- `REPORT` emits aggregate metrics. `REPORT <id>` emits one stop's canonical data.
- `EXIT` or `QUIT` ends the session (also at EOF). Blank lines are ignored.

## Metric definitions

For nonempty registries, `mean_opacity` is floor(total / count). Median uses
sorted opacities and floors an even pair's average. `p90_opacity` is the
nearest-rank 90th percentile at index `ceil(9*n/10)-1` (index `n-1` for empty).
`outliers` counts values strictly greater than twice the mean. Empty registry
metrics are all zero. One low-level syntax or domain failure prints
`ERR <CODE>` and never terminates the process.
