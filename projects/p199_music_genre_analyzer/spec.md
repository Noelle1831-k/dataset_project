# Music Genre Analyzer — Symbolic CLI Specification

## Purpose
Maintain a deterministic library of symbolic music tracks. Each track stores tempo and
integer audio features. Genre prediction is computed from feature distances to fixed
genre profiles, producing a confidence in basis points. The engine supports CRUD,
undo, filtering/ranking, and aggregate statistics over stdin/stdout only.

## Line protocol
- One command per line. Blank or whitespace-only lines are ignored.
- `QUIT` or end of input exits with status 0.
- Every malformed command prints exactly one `ERR <CODE>` line and does not mutate state.
- Integers are base-10, may carry a leading `-`; no floating point input is accepted.

## Track fields
`id` 1..999999, `bpm` 40..220, `energy` 0..100, `acoustic` 0..100,
`valence` 0..100, `duration_ms` 1000..1200000.

## Commands
### ADD id bpm energy acoustic valence duration_ms
Creates a track. Prints `OK ADD <id> <genre> <confidence>`.
Errors: `ERR ARGS`, `ERR RANGE`, `ERR EXISTS`.

### UPDATE id bpm energy acoustic valence duration_ms
Replaces all numeric features of an existing track. Prints
`OK UPDATE <id> <genre> <confidence>`.
Errors: `ERR ARGS`, `ERR RANGE`, `ERR NOT_FOUND`.

### DEL id
Deletes a track. Prints `OK DEL <id>`. Errors: `ERR ARGS`, `ERR NOT_FOUND`.

### UNDO
Reverts the latest ADD, UPDATE, or DEL. Prints `OK UNDO <op> <id>`.
Errors: `ERR ARGS`, `ERR EMPTY_HISTORY`.

### PREDICT id
Prints `PREDICT <id> <genre> <confidence> <runner_up> <margin>`.
Errors: `ERR ARGS`, `ERR NOT_FOUND`.

### RANK <genre|ALL> <k>
Filters by predicted genre and ranks by confidence descending, then energy
descending, then id ascending. `k` is 1..100. Prints `RANK <returned> <filter>` then
one `R <position> <id> <genre> <confidence>` line per result.
Errors: `ERR ARGS`, `ERR GENRE`, `ERR RANGE`.

### STATS
Prints `STATS <count> <avg_bpm> <avg_energy> <avg_acoustic> <avg_valence>
<avg_duration> <top_genre> <top_count> <avg_confidence>`.
Averages are floor division of non-negative totals. An empty library prints
`STATS 0 0 0 0 0 0 NONE 0 0`. Errors: `ERR ARGS`.

## Classifier
Profiles are (bpm, energy, acoustic, valence):
`classical (90,25,90,45)`, `jazz (120,45,75,55)`, `pop (118,70,30,75)`,
`rock (140,85,20,60)`, `electronic (128,80,10,65)`.
For each genre:
`distance = |bpm-tb|*20 + |energy-te|*15 + |acoustic-ta|*10 + |valence-tv|*10`
`score = 10000 - distance`.
The highest score wins; ties are broken lexicographically by genre name. Confidence
is the winning score. Margin is winning score minus runner-up score.
