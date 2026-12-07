# Music Progression Analyzer — CLI Protocol

Pure stdin -> stdout line protocol. One command per line, whitespace separated
tokens. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every invalid line prints `ERR <CODE>` and execution continues with exit code 0.

## Note and chord syntax

* Note: letter `A`-`G` with optional single accidental `#` or `b` (e.g. `C`, `F#`, `Bb`).
* Pitch class: `C=0 D=2 E=4 F=5 G=7 A=9 B=11`, accidentals +1 / -1, modulo 12.
* Quality: one of `maj min dim aug dom7 min7 maj7` (default `maj`).
* Chord token: `<note>[:<quality>]`, e.g. `C`, `F#:min`, `Bb:dom7`; an omitted quality means `maj`.

## Commands

### `LOAD <id> <root> <mode> <tempo> <chord> [chord...]`
Upsert a track. `id` = 1..16 chars of `[A-Za-z0-9_]`, not the reserved word `ALL`.
`mode` in `maj|min`; `tempo` integer 40..240; 1..24 chords; at most 32 new tracks.
Errors: `ERR ARG`, `ERR ID`, `ERR KEY`, `ERR TEMPO`, `ERR CHORD`, `ERR CAPACITY`.
Success: `OK LOAD <id> <len>`.

### `APPEND <id> <chord> [chord...]`
Append chords to an existing track (total must stay <= 24).
Errors: `ERR ARG`, `ERR ID`, `ERR CHORD`, `ERR CAPACITY`. Success: `OK APPEND <id> <len>`.

### `SET <id> <index> <chord>`
Replace the 0-based chord at `index` (0 <= index < len).
Errors: `ERR ARG`, `ERR ID`, `ERR RANGE`, `ERR CHORD`. Success: `OK SET <id> <index> <token>`.

### `DEL <id> <lo> <hi>`
Delete the inclusive 0-based range, leaving at least one chord.
Errors: `ERR ARG`, `ERR ID`, `ERR RANGE`, `ERR EMPTY`. Success: `OK DEL <id> <removed> <len>`.

### `UNDO [n]`
Roll back up to `n` (default 1, 1..64) mutations. Fewer available means undo all.
Errors: `ERR ARG`, `ERR NOHIST`. Success: `OK UNDO <applied> <remaining>`.

### `ANALYZE <id|ALL>`
Per track report; `ALL` prints a global statistics block.
Errors: `ERR ARG`, `ERR ID`.

Per-track lines:
```
TRACK <id> <keynote> <mode> <tempo> <len>
METRICS <distinct> <motion> <tension> <cadence> <complexity>
CHORD <index> <canonical-token> <roman> <chord-tension>
PATTERN <count> <a>-<b>
END
```

Global lines:
```
STATS <tracks> <chords> <mean> <median> <distinct> <tension>
QUAL <maj> <min> <dim> <aug> <dom7> <min7> <maj7>
ROOT <12 counts for pitch classes 0..11>
END
```

### `RANK <k>`
Rank tracks by descending complexity, then ascending length, then ascending id.
`k` must be 1..50; only the first `k` rows are printed.
Errors: `ERR ARG`. Output:
```
RANK <rows>
<position> <id> <score> <len>
END
```

## Integer metrics

* `distinct` — distinct chord root pitch classes in the track.
* `motion` — sum of shortest circle-of-fifths distances between adjacent roots
  (circle position of a root is `root*7 mod 12`).
* `tension` — sum of base quality tension (`maj 0, min 1, dim 3, aug 4,
  dom7 2, min7 2, maj7 1`) plus 2 for every chord root outside the key scale.
* `cadence` — adjacent pairs moving up a perfect fourth (5 semitones) that land
  on the key root.
* `complexity = len*3 + distinct*2 + motion + tension*2 + cadence*5`.

Roman numerals are mapped from the semitone offset against the key; lowercase
for `min/dim/min7`, uppercase otherwise, accidentals `b`/`#` prefixed.

Pattern detection counts repeated two-interval windows
(`delta[i] = (pc[i+1]-pc[i]+12) % 12`); the highest count wins, ties broken by
smallest `(a,b)`; `PATTERN 0 0-0` when fewer than three chords.
