# Music Chord Progression Enhancer — CLI Contract

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic (tension points, no floating point).
Every invalid input prints a single `ERR <CODE>` line and keeps the process alive (exit 0).

## Chord tokens

`<roman><extension>[/<bass>]`
- roman: `I II III IV V VI VII` (uppercase = major triad, lowercase = minor triad)
- extension: one of ``(none)``, `7`, `9`, `6`, `sus4`, `dim`, `aug`
- bass: `/1`, `/2`, `/3` = first/second/third inversion (omitted = root position)

Examples: `I`, `vi`, `V7`, `ii9`, `V7/2`, `viidim` (roman `vii` followed by the lowercase extension `dim`).
Canonical render uses a lowercase roman for minor chords, so `vi` stays `vi` and `Vdim` renders as `v dim` without the space: `vidim`.

Keys: `C Db D Eb E F F# G Ab A Bb B`. Modes: `major minor`.
Progression ids: `[A-Za-z0-9_]`, length 1..16. Limits: 64 progressions, 32 chords each.

## Commands

`LOAD <id> <key> <mode> <chord,chord,...>` — create a progression (1..32 chords). `ERR DUP_ID` if the id exists.
`ADD <id> <pos> <chord>` — insert before 1-based position `pos` (1..len+1).
`SET <id> <pos> <chord>` — replace the chord at 1-based position (1..len).
`DEL <id> <pos>` — remove the chord at 1-based position (1..len); a progression may become empty.
`SUGGEST <id> <pos> <kind>` — kind in `EXT SUB INV`. Prints:
```
SUGGEST <id> <pos> <kind> <n>
CAND <i> <chord> <cost>
```
`ANALYZE <id>` — prints:
```
ANALYZE <id> <key> <mode> <len> <tension> <cadence> <unique> <score>
FUNC TONIC <n>
FUNC SUBDOMINANT <n>
FUNC DOMINANT <n>
```
`SHOW <id>` — prints `SHOW <id> <len>` then `CHORD <pos> <chord> <function> <tension>` per chord.
`RANK <k>` — prints `RANK <n>` then `ROW <rank> <id> <score>`, ordered by score descending then id ascending, at most `k` rows.
`STATS` — prints `STATS <progs> <chords> <avg_len> <max_len> <authentic>`.
`UNDO` — reverts the most recent mutation (LOAD/ADD/SET/DEL). `ERR EMPTY` when nothing is undoable.

## Integer harmony model

tension(chord) = base[mode][degree] + ext_add[ext] + bass*12 + 8 (if the chord quality is not the diatonic quality of that degree).
- base major = `0 20 15 10 25 5 35`, base minor = `0 30 15 12 25 8 35`
- ext_add = `0 30 55 10 20 40 50` for `` `7` `9` `6` `sus4` `dim` `aug` ``
- cadence (last two chords only): `V->I` 100, `IV->I` 60, `V->vi` 35, otherwise 0
- score = `500 + cadence + unique_degrees*12 + min(len,8)*8 - tension//2`
- avg_len = `total_chords // progs` (0 when empty)

Function classes: TONIC = I, iii, vi; SUBDOMINANT = ii, IV; DOMINANT = V, vii.

## Error codes

`ERR SYNTAX` (wrong arity/token shape), `ERR UNKNOWN_CMD`, `ERR ARG` (bad integer / kind),
`ERR NO_PROGRESSION`, `ERR DUP_ID`, `ERR RANGE` (position out of range), `ERR CHORD`,
`ERR KEY`, `ERR MODE`, `ERR ID`, `ERR EMPTY` (undo stack empty), `ERR LIMIT`.
