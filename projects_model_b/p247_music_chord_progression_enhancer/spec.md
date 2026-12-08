# Music Chord Progression Enhancer (Model-B)

## Protocol

Reads one command per stdin line. Blank lines are ignored. `EOF`, `EXIT`, and
`QUIT` terminate with status 0. Every invalid command prints exactly one
`ERR <CODE>` line and leaves state unchanged; the process still exits 0.

Chord IDs are 1-16 ASCII alphanumerics or underscores, normalized to uppercase.
Roots are `C D E F G A B`. Qualities are `maj min sus4 min7 dom7 dim7`.
Beats are integers from 1 through 16 inclusive.

## Harmonic score

Root indices are C=0 through B=6. The interval distance is the absolute index
difference folded into `0..3` (for example C to B is distance 1). Root-motion
bonus values for folded distances 0..6 are `30 10 50 20 40 25 15`.
Quality tension values are `maj=100 min=120 sus4=140 min7=160 dom7=180 dim7=220`.
A chord's complexity is `tension + root_bonus + beats*5`; the first chord gets
no root-motion bonus. All arithmetic is exact integer arithmetic.

## Commands

* `DEFINE <id> <root> <quality> <beats>` adds a chord at the end of the progression.
* `UPDATE <id> <root|quality|beats> <value>` changes one field in place.
* `REMOVE <id>` deletes a chord and closes the sequence gap.
* `ROLLBACK <steps>` restores the snapshot that many committed mutations back.
* `FILTER [root=R] [quality=Q] [min_beats=N] [max_beats=N] [sort=id|score] [limit=K]`
  prints `MATCH <n>` followed by canonical chord rows. Default order is ID
  ascending; score order is complexity descending then ID ascending.
* `SUGGEST <id>` prints EXT, SUB, and INV suggestions with integer scores.
* `REPORT` prints count, beats, average tension, total and median complexity,
  and the top three chords by score.

A successful mutation is committed to the journal as a snapshot. The initial
empty state is snapshot zero, so `ROLLBACK 1` after one mutation returns to empty.
Mutating commands return `OK <COMMAND> <id> <complexity>`; remove and rollback
return compact canonical confirmations.

## Enhancement formulas

EXT follows the cycle `maj->dom7->sus4->maj` or `min->min7->dim7->min7`, scoring
`tension(next) + beats*5 + 25`. SUB moves four diatonic steps upward and uses
`min` for a major source, `maj` for a minor source, otherwise `sus4`, scoring
`tension(sub) + beats*5 + 40`. INV chooses `(root_index + beats) mod 3`, scoring
`60 + inversion*15 + tension(current)/2`.

## Errors

`ERR SYNTAX`, `ERR UNKNOWN_COMMAND`, `ERR BAD_ID`, `ERR BAD_ROOT`,
`ERR BAD_QUALITY`, `ERR BAD_BEATS`, `ERR BAD_FIELD`, `ERR BAD_VALUE`,
`ERR DUP_ID`, `ERR NOT_FOUND`, `ERR ROLLBACK_RANGE`, `ERR BAD_FILTER`,
`ERR BAD_LIMIT`.
