# Music Scale Builder — CLI Specification

Deterministic, integer-only symbolic scale engine. Input is a line protocol on
stdin; output is line oriented stdout. Blank lines are ignored, `QUIT` or EOF
terminates with exit code 0. Every malformed request prints `ERR <CODE>` and
leaves the state untouched.

## State

A *scale* has an id (1..16 chars from `a-z`, `0-9`, `_`), a root pitch class
(0..11), an inclusive octave range `lo..hi` (0..8, `hi >= lo`) and up to 12
degrees. A degree is a semitone offset (0..11) from the root. Degrees are kept
sorted ascending; a degree *index* is 1-based in that sorted order. At most 64
scales may exist at once.

`span(scale) = 12*(hi-lo) + last_degree - first_degree`, and `0` when the scale
has no degrees. Undo snapshots keep at most 16 prior states.

## Commands

| Command | Success output | Notes |
| --- | --- | --- |
| `CREATE <id> <root> <lo> <hi>` | `OK CREATED <id>` | duplicate id -> `ERR DUP_ID` |
| `ADD <id> <semitone>` | `OK ADDED <id> <n>` | `n` = new degree count |
| `SET <id> <index> <semitone>` | `OK SET <id> <n>` | replaces and re-sorts |
| `DEL <id> <index>` | `OK DELETED <id> <n>` | `n` may become 0 |
| `RANGE <id> <lo> <hi>` | `OK RANGE <id> <lo> <hi>` | |
| `SHOW <id>` | block below | |
| `LIST <root|*>` | scale summary lines + `COUNT <k>` | sorted by id asc |
| `TOP <k>` | `RANK pos id n span` lines + `TOP <m>` | |
| `STATS` | `STATS` line + `DIST` lines | |
| `UNDO` | `OK UNDO <depth>` | `ERR EMPTY_HISTORY` when empty |

`SHOW <id>`:

```
SCALE <id> <root> <lo> <hi> <n>
DEG <i> <semitone> <delta>        # delta = semitone(i) - predecessor, root = 0
PITCH <i> <midi>                  # every degree for every octave in lo..hi
SPAN <span>
CENTS <span*100>
```

`LIST` prints `SCALE <id> <root> <lo> <hi> <n>` for each match then `COUNT <k>`.
`TOP k` ranks by degree count desc, span desc, root asc, id asc; each selected
scale prints `RANK <position> <id> <n> <span>`, followed by `TOP <m>` where
`m = min(k, number of scales)`.

`STATS` prints:

```
STATS <scales> <degrees> <mean> <median> <maxdeg> <empty>
DIST <degree_count> <scale_count>   # sorted by degree_count asc
```

`mean` and `median` are floor integer values; `median` is the lower median of
the per-scale degree counts.

## Error codes

`ERR SYNTAX` (arity, unknown command, bad id, unparsable integer),
`ERR DOMAIN` (integer out of range for the field), `ERR NOENT` (unknown id or
degree index), `ERR DUP_ID`, `ERR DUP_DEGREE`, `ERR FULL` (capacity), and
`ERR EMPTY_HISTORY`. Integers accept an optional sign, digits only, at most 12
characters, absolute value <= 1000000 before field validation. Exit code stays
0 for every error.
