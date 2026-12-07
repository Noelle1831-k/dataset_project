# p206_music_chord_finder — Symbolic Chord Finder

A pure stdin/stdout engine for symbolic songs. Pitch classes are integers `0..11`
(C=0). A song stores an ordered chord sequence; `ADD` appends a chord and `DEL`
removes one by 1-based position. `UNDO` reverts the latest `SONG`, `ADD`, or `DEL`.
Every mutation has an inverse action on a bounded history stack.

## Commands

- `SONG <id> <key> <tempo>` — create a song. `key` 0..11, `tempo` 40..240.
- `ADD <id> <root> <quality> <beats>` — append. Root 0..11, beats 1..8.
- `DEL <id> <pos>` — delete a 1-based chord position.
- `UNDO` — restore the latest mutation.
- `QUERY <id> <quality|ANY> <lo> <hi>` — list chords at 1-based positions.
- `DETECT <id> <pcs>` — score chord templates against 1..6 pitch classes.
- `STATS <id>` — aggregate counts, beats, distinct roots, common root.

Qualities: `maj`, `min`, `dim`, `aug`, `sus4`, `dom7`, `min7`, `maj7`.

## Output

Successful mutations print `OK ...`; undo prints `UNDO ...`. `QUERY` prints
`Q <pos> <start> <root> <quality> <beats>` lines followed by `QEND <count>`.
`DETECT` prints a `BEST` line, two `ALT` lines, then `DETECT_END`. `STATS` prints
one fixed key/value line. Blank lines and `#` comments are ignored. `QUIT` or EOF
stops the engine. Invalid input prints an `ERR <CODE>` line and execution continues.
