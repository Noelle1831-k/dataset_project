# p227_music_harmonizer

Symbolic, deterministic stdin/stdout music harmonizer. Blank lines are ignored;
`QUIT` or EOF exits with status 0. All output is line based and every rejected
operation prints `ERR <CODE>` without terminating the session.

## Grammar

- `ADD <id> <root> <mode> <tempo> <level>`
- `NOTE <id> <pitch> <duration>`
- `HARMONIZE <id> <style>`
- `SET <id> <field> <value>`
- `DEL <id>`
- `UNDO`
- `LIST [ALL | TOP <k> | FILTER <min-level> | STATS | SHOW <id>]`

Roots are chromatic names `C` through `B` (`C#`, `F#`, `A#` included). Modes are
`MAJOR` or `MINOR`; styles are `THIRD`, `FIFTH`, `SIXTH`, `OCTAVE`; fields are
`TEMPO`, `LEVEL`, `ROOT`, `MODE`. IDs start with an ASCII letter and contain at
most 24 letters, digits, `_` or `-`. Tempo is 30..240, level 0..100, pitch
0..127, duration 1..16. A track holds at most 128 notes.

## Harmony model

Harmony notes are derived from the leading melody notes. The number harmonized
is `ceil(notes * level / 100)`, implemented integer-only as
`(notes * level + 99) / 100`. Thirds and sixths use the mode interval (major
third 4 / minor third 3, major sixth 9 / minor sixth 8); fifths use 7 and
octaves use 12. The result is octave-wrapped into 0..127 and moved upward into
the selected root scale when necessary. The quality score combines coverage,
level, longest nondecreasing melodic run and distinct harmony pitch count,
capped at 1000. Ranking is score descending, level descending, then ID ascending.

Undo restores a complete deep snapshot taken immediately before the most recent
successful mutation; the history keeps at most 32 snapshots.
