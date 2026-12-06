# Music Key Signature Finder

A deterministic stdin/stdout engine that stores collections of pitch classes and
identifies the most likely major or natural-minor key signature. Pitch classes use
integers `0..11` or note names `C, C#, Db, ...`; output names use the sharp spelling.

## Protocol

Every non-blank input line is one command. Tokens are separated by arbitrary
whitespace. Unknown commands and malformed arguments print `ERR <CODE>` and the
process continues. `QUIT` or end-of-input exits with status 0.

## Commands

- `ADD <id> <notes...>` creates a collection. `id` is a positive integer and there
  may be 1..12 notes. A duplicate id yields `ERR ID_EXISTS`. Success:
  `OK ADD <id> <note_count>`.
- `UPDATE <id> <notes...>` replaces all notes of an existing collection. Missing id
  yields `ERR NO_ID`. Success: `OK UPDATE <id> <note_count>`.
- `DELETE <id>` removes an existing collection. Success: `OK DELETE <id>`.
- `FIND <id>` reports the best key signature for the collection:
  `KEY <tonic> <major|minor> <confidence_bp> <score> <in_scale>/<note_count>`.
- `RANK <k>` reports the top `k` collections. The first line is `RANK <shown>`;
  each following line is `ITEM <position> <id> <tonic> <mode> <confidence_bp>`.
- `STATS` reports:
  `STATS <count> <total_notes> <avg_bp> <median_bp> <min_bp> <max_bp> <major> <minor>`.
- `UNDO` reverses the most recent successful mutation. It prints
  `UNDO <ADD|UPDATE|DELETE> <id> <session_count>`, or `ERR NO_UNDO` if empty.

## Key-finding algorithm

There are 24 candidate keys: twelve major tonics and twelve natural-minor tonics.
A scale contains seven pitch classes. For every input note, an in-scale note earns
100 points and an out-of-scale note loses 45. A tonic occurrence earns 30 bonus
points and a dominant occurrence (tonic plus seven semitones) earns 15. The raw
score is an integer. Confidence is `max(0, min(10000, score*10000/(130*n)))`.
Candidates are ordered by score descending, then tonic pitch ascending, then
`major` before `minor`. Ties are therefore stable across all four languages.

`RANK` orders collections by confidence descending, then score descending, then
id ascending. `STATS` uses floor division for the integer mean; the median of an
even-sized population is the floor of the mean of the two central values. Values
are computed from each collection's best key result. Empty state reports all zeros.

## Errors

`ERR CMD`, `ERR ARG`, `ERR ID_EXISTS`, `ERR NO_ID`, `ERR NO_UNDO`, `ERR NOTE`.
All errors exit 0. Note names accept a letter A..G plus at most one `#` or `b`;
integers must be in `0..11`. Recoverable commands after an error must work normally.
