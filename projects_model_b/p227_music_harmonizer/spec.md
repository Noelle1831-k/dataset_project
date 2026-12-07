# Music Harmonizer — Model-B CLI Specification

## Stream contract
The engine reads UTF-8 lines from stdin and writes canonical ASCII lines to stdout.
Blank lines are ignored. `EXIT`, `QUIT`, or end-of-file terminate with status 0.
Every malformed request produces exactly `ERR <CODE>` and leaves state unchanged.
Unknown commands and commands with unknown/duplicate arguments produce `ERR SYNTAX`.

## Commands
- `LOAD id=<id> key=<0..11> style=<STYLE> level=<0..100> notes=<n,n,...>`
  Registers 1..16 MIDI notes (0..127), computes harmony, and commits a version.
- `HARMONIZE id=<id> [level=<0..100>] [style=<STYLE>]`
  Recomputes a registered track and commits a version.
- `UPDATE id=<id> [key=<0..11>] [style=<STYLE>] [level=<0..100>] [notes=<...>]`
  Requires at least one editable field, then recomputes and commits.
- `REMOVE id=<id>` removes a track and commits.
- `ROLLBACK version=<n>` restores the snapshot at a committed version.
- `FILTER [key=] [style=] [level_min=] [level_max=] [sort=id|score|level|key] [top=<n>]`
  Lists matching tracks; defaults to id order with no cap.
- `REPORT [id=<id>]` emits one track summary or a global rollup.

## Domain constants
Styles and their five ascending intervals:
`CLASSIC=3,7,12,16,19`, `JAZZ=4,7,11,14,18`,
`FOLK=2,5,9,12,16`, `CINEMA=5,8,12,17,21`.
Voices are `2 + level/30`. For note index `i` and voice `v`, the raw
harmony MIDI value is `base + interval[v] + ((key + 2*i + level) % 3) - 1`.
Values outside `0..127` are clipped and counted as tension.

## Derived integers
`total_interval` is the sum of raw-minus-base over all generated harmony notes.
`mean = total_interval / harmony_count` (non-negative floor division).
`score = (total_interval*5 + harmony_count*11 + level*7 + note_count*13)/10`.
Report and leaderboard order use descending score, then ascending id.

## Errors
`SYNTAX` malformed line/arguments, `VALUE` type/range failure,
`EXISTS` duplicate id, `NOT_FOUND` missing id, `RANGE` invalid bounds,
`UNKNOWN` unknown command, `EMPTY` no matching report target.
All errors still exit 0.

## Rollback
Version 0 is the empty initial state. Successful LOAD/HARMONIZE/UPDATE/REMOVE
append a snapshot. ROLLBACK truncates later history and makes the restored
version current; a later mutation advances from that version.
