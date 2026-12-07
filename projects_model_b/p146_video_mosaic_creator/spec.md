# Video Mosaic Creator — Model-B line protocol

Deterministic `stdin` -> `stdout` engine for arranging short clips on a mosaic
grid. Every value is an integer; no clocks, no randomness, no file I/O.

## State

* `clips` — at most 200 registered clips, keyed by `clip_id`.
* `grid` — default `1 x 1`, each dimension `1..12`, `rows*cols <= 144`.
* `cells` — 0-based cell index -> `clip_id`; a clip occupies at most one cell.
* `journal` — one snapshot per successful mutation, used by `ROLLBACK`.

## Commands

| Command | Grammar | Success output |
|---|---|---|
| `REGISTER` | `<id> <duration_ms> <motion> <tag>` | `OK REGISTER id=... clips=N` |
| `REMOVE` | `<id>` | `OK REMOVE id=... clips=N cells=K` |
| `GRID` | `<rows> <cols>` | `OK GRID rows=R cols=C cells=CAP filled=K` |
| `LAYER` | `<cell_index> <id>` | `OK LAYER cell=I id=... filled=K` |
| `FILTER` | `<min_motion> <tag|*>` | `FILTER ... matched=N` + `MATCH ...` rows |
| `RENDER` | `<speed_bp>` | `RENDER ...` line + `TOP ...` rows |
| `ROLLBACK` | `<steps>` | `OK ROLLBACK steps=N depth=D clips=N cells=K` |
| `EXIT` / `QUIT` | — | exits `0` silently |

Ranges: `duration_ms` 100..60000, `motion` 0..1000, `rows`/`cols` 1..12,
`speed_bp` 100..40000 (basis points, `10000` = 1.0x), tag `1..8` lowercase
letters, id `[a-z][a-z0-9_]{0,15}`. Canonical integers only: digits, no `+`,
no `-`, no leading zero (except `0` itself).

## Derived arithmetic (all integer, non-negative)

```
eff(cell)   = duration_ms * 10000 // speed_bp
loop_ms     = max eff over filled cells
total_ms    = sum eff over filled cells
mean_ms     = total_ms // filled
median_ms   = sorted(lower-middle index)          n even -> (n-1)//2
p90_ms      = sorted[(9*n)//10]                   clamped to n-1
outliers    = count(eff > 2 * median_ms)
util_bp     = filled * 10000 // capacity
```

`RENDER` requires at least one filled cell. `TOP` rows rank by `motion`
descending, then `eff` descending, then `clip_id` ascending, at most 3 rows.

## Errors (always exit `0`, one line, state unchanged)

`ERR SYNTAX`, `ERR ARGS`, `ERR RANGE`, `ERR UNKNOWN`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR LIMIT`, `ERR EMPTY`.

## Modules

`lexer` tokenizes and validates tokens; `domain` holds entities, bounds and
playback arithmetic; `registry` is the indexed store and snapshot source;
`ops` applies policy and journals mutations; `journal` replays snapshots;
`search` filters, sorts and ranks; `metrics` rolls up statistics and formats
lines; `main` routes commands over the stdin loop.
