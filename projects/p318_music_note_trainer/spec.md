# Music Note Trainer CLI

A deterministic, symbolic note-recognition trainer. Exercises are defined by a
starting pitch class, an interval, and a difficulty. Each answer is compared to
the target pitch class `(note + interval) % 12`. All arithmetic is integer-only.

## Commands

- `ADD <id> <note> <interval> <difficulty>` creates an exercise.
  Ranges: id 1..999999, note 0..11, interval 1..12, difficulty 1..5.
  Output: `OK ADD <id>`; duplicate id: `ERR DUP_ID`.
- `ANSWER <id> <pitch>` submits a pitch class in 0..11.
  Output: `OK ANSWER <id> CORRECT <attempts> <correct>` or `... WRONG ...`.
- `UPDATE <id> <note> <interval> <difficulty>` replaces exercise content while
  preserving attempt counters. Output: `OK UPDATE <id>`.
- `DELETE <id>` removes an exercise. Output: `OK DELETE <id>`.
- `UNDO` reverses the most recent successful ADD/ANSWER/UPDATE/DELETE.
  Output: `OK UNDO`; `ERR EMPTY_HISTORY` if there is nothing to undo.
- `RANK <minDiff> <maxDiff> <k>` prints matching exercises ranked by accuracy
  basis points descending, attempts descending, then id ascending. `k=0` means
  all matches. First line `RANK <n>`, then `<id> <attempts> <correct> <accuracy_bp> <difficulty>`.
- `STATS` prints one aggregate line:
  `STATS exercises=<e> attempts=<a> correct=<c> accuracy_bp=<bp> avg_diff_cx=<d>`
  where `avg_diff_cx` is the mean difficulty multiplied by 100, floored.

Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. Invalid
commands never terminate the process; they print an `ERR <CODE>` line and the
next line is processed normally. Error codes: `SYNTAX`, `TYPE`, `RANGE`,
`MISSING`, `DUP_ID`, `EMPTY_HISTORY`.
