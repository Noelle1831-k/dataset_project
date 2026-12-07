# Music Scale Generator — symbolic scale engine

Deterministic stdin -> stdout engine. Every command emits exactly one line.
Blank lines are ignored. `QUIT` (any letter case) or end of input exits with code 0.
All failures print `ERR <CODE>` and never abort the run.

## State

A scale is `id -> (root, pattern)`.

- `root` is a pitch class integer in `[0, 11]` where `0 = C`.
- `pattern` is a comma separated list of 1..12 semitone offsets, ascending,
  starting at `0`, each in `[0, 11]` (one octave of a scale).
- `span` is the last offset, `degrees` is the number of offsets.
- `id` is 1..12 chars, lowercase `a-z` first, then `a-z`, `0-9`, `_`.

Identifiers are case sensitive. Command verbs are case insensitive.

## Commands

| Command | Arity | Success output |
|---|---|---|
| `DEFINE id root pattern` | 4 | `OK DEFINE <id> <degrees> <span>` |
| `UPDATE id root pattern` | 4 | `OK UPDATE <id> <degrees> <span>` |
| `DELETE id` | 2 | `OK DELETE <id>` |
| `UNDO [steps]` | 1-2 | `OK UNDO <stepsApplied>` |
| `NOTES id octaves` | 3 | `NOTES <id> <count> <midi>:<name> ...` |
| `RANK k [root]` | 2-3 | `RANK <count> <id>:<score> ...` |
| `STATS` | 1 | `STATS <count> <degrees> <spanSum> <spanMean> <spanMedian> <topRoot> <topSpan>` |

- `octaves` is in `[1, 6]`. Notes are `60 + root + 12*octave + offset`; any MIDI
  number above `127` is skipped (`COUNT` reflects the surviving notes).
  Names are sharp spellings, `midi/12 - 1` as the octave (`60 -> C4`).
- `k` is in `[1, 64]`. Ranking score is `degrees * 1000 // (span + 1)`, ordered
  by score descending, then span ascending, then identifier ascending.
  An optional `root` filter restricts the candidate set; no match gives `RANK 0`.
- History keeps the last 64 inverse actions (`DEFINE`, `UPDATE`, `DELETE`).
  `UNDO` without an argument replays one action.
- `STATS` over an empty store prints `STATS 0 0 0 0 0 -1 0`. Median of an even
  count is the floored average of the two middle spans. `topRoot` is the most
  frequent tonic (smallest pitch class on ties), `-1` when empty.

## Error codes

| Code | Condition |
|---|---|
| `ERR ARG` | wrong arity, unparsable integer, value out of range |
| `ERR ID` | identifier fails the naming rule |
| `ERR PATTERN` | pattern empty, non numeric, out of range, not ascending, or not starting at 0 |
| `ERR DUP` | `DEFINE` on an existing identifier |
| `ERR NOENT` | identifier not present |
| `ERR UNDO` | fewer recorded actions than requested steps |
| `ERR CMD` | unknown verb |

Integers accept one optional leading `+` or `-`; magnitude is capped at 9 digits.
