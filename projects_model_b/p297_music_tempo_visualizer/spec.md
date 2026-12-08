# Music Tempo Visualizer (Model B)

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminate with exit code 0. Invalid input prints one `ERR <CODE>` line and processing continues.

## Vocabulary
- Track id: 1..16 chars, first ASCII letter, then letters/digits/`_`/`-`.
- Style: `wave`, `bars`, `heat`.
- Tempo: integer BPM 20..300. Base load BPM is 40..240. Bars: 4..32.
- Width: 8..64. A track starts with per-bar value `base + ((i * 3) % 7) - 3`.

## Commands
- `LOAD id=<id> bpm=<base> bars=<n> style=<style>` creates a track or returns `ERR DUPLICATE`.
- `SET id=<id> bar=<index> bpm=<value>` changes one bar and pushes its previous value to the undo journal.
- `ROLLBACK id=<id>` reverses the latest SET for that track, or returns `ERR EMPTY`.
- `REPORT id=<id>` prints n/min/max/mean_x100/median_x2/var_x100/peak/style.
- `VISUALIZE id=<id> mode=<style> width=<n>` prints a header then a `SPARK` line of exactly width chars.
- `FILTER min_bpm=<n> max_bpm=<n> [style=<style>]` selects tracks by mean BPM, sorted mean descending then id ascending.
- `LEADERBOARD metric=<mean|peak|variance> k=<n>` ranks at most k tracks.
- `EXIT` / `QUIT` stop the session.

## Integer formulas
- `mean_x100 = sum * 100 // n`
- `median_x2`: even size adds the two central values; odd size doubles the central value.
- `var_x100 = (n * sumsq - sum * sum) * 100 // (n * n)`
- Visualization level: if max == min use level 2; otherwise `((bpm - min) * 4) // (max - min)`, clipped to 0..4.
- Palettes: wave `.~-+*`, bars `.:|#@`, heat `-=+*#`.
- Column `j` samples bar `(j * bars) // width`.

## Errors
`ERR SYNTAX` malformed command/arguments; `ERR BAD_ARG` invalid type/range/style; `ERR NOT_FOUND` missing track; `ERR DUPLICATE` existing id; `ERR EMPTY` no undo entry.
