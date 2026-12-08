# Harmonic Loop Creator (Model-B)

A line-oriented harmonic progression workspace. Input is read from stdin; blank
lines are ignored, and `EXIT`, `QUIT`, or EOF terminates the process with code 0.

## Commands

- `CREATE <loop> <tempo> <key>` — create an empty loop. tempo 20..300, key 0..11.
- `SET <loop> <slot> <degree> <quality> <beats>` — insert or replace a chord.
  slot 0..31, degree 0..11, beats 1..16, quality one of maj/min/dim/aug/sus.
- `REMOVE <loop> <slot>` — remove a populated chord slot.
- `ROLLBACK <loop> <steps>` — restore the loop to the state before the last
  `steps` successful writes. Steps 1..64.
- `FILTER <quality> <min_beats> <max_beats>` — inclusive event scan, sorted by
  loop id and slot.
- `REPORT <loop>` — integer chord statistics and a stable/dense status.
- `LEADERBOARD <n>` — highest loop scores first, then loop id ascending.

## Output grammar

Success lines begin with `OK`, event scans with `EVENT`, reports with `REPORT`,
and ranking rows with `RANK`. Invalid input produces exactly one `ERR <CODE>`
line and never changes state. Codes are `SYNTAX`, `ARG`, `NOT_FOUND`, `EXISTS`,
`EMPTY`, and `RANGE`.

Scores are exact integers: each chord contributes `beats * 10 + bonus[quality]
+ degree % 3`; bonuses are maj 8, min 6, dim 3, aug 4, sus 5. A loop score adds
`tempo / 10` and the key number. The report status is `dense` when total beats
exceed 32 or more than one augmented chord exists; otherwise it is `stable`.
