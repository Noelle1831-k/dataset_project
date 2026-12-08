# Thumbnail Maker (Model-B)

A stdin/stdout line protocol for managing deterministic thumbnail projects.
Every command is whitespace tokenized; blank lines are ignored and `EXIT`/`QUIT`
or EOF terminates with status 0. Invalid input prints one `ERR <CODE>` line and
processing continues.

## Entities

A project has `id`, `width` (64..4096), `height` (64..4096), a single-token
`title` (1..24 characters), `style` in `CLEAN|BOLD|VIVID`, `filter` in
`NONE|WARM|COOL|MONO`, state `DRAFT|READY`, revision, render count, score and
checksum. IDs are 1..16 uppercase letters, digits or underscores.

## Commands

- `CREATE <id> <width> <height> <title> [style=X] [filter=Y]`
- `UPDATE <id> key=value ...` where keys are width, height, title, style, filter
- `REMOVE <id>`
- `RENDER <id>`
- `FILTER [state=X] [style=X] [filter=X] [min_width=N] [max_width=N] [min_height=N] [max_height=N] [min_score=N] [max_score=N]`
- `LEADERBOARD <k> [sort=score|area]`
- `REPORT [id]`
- `ROLLBACK <n>`

Rendering uses exact non-negative integer arithmetic: a resolution component,
aspect-ratio closeness to 16:9, title length, style and filter bonuses, clamped
to 0..10000. Checksums are a polynomial rolling hash modulo 1000000007.
Updates reset a project to DRAFT. Rollback restores full registry snapshots.
Filtering and leaderboards break ties by ascending ID; leaderboards include
READY projects only. Aggregate reports expose floor-divided averages, median
area and a nearest-rank 90th percentile.
