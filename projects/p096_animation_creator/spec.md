# Animation Creator — deterministic CLI specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid input prints one line `ERR <CODE>` and keeps the session alive.

## Commands

| Command | Arguments | Success output |
| --- | --- | --- |
| DEF | `<id> <name> <kind>` | `OK DEF <id>` |
| KEY | `<id> <frame> <x> <y> <ease>` | `OK KEY <id> <frame> <count>` |
| DEL | `<id>` | `OK DEL <id> <keys>` |
| QUERY | `<id> <frame>` | `POS <id> <frame> <x> <y>` |
| LIST | `<kind or ->` | `LIST <kind> <count>` plus `T <id> <name> <kind> <keys> <motion>` |
| RANK | `<k>` | `RANK <m>` plus `R <rank> <id> <motion>` |
| STATS | none | `STATS tracks=<n> keys=<k> motion=<m> mean=<x> median=<x> span=<s>` |
| UNDO | none | `OK UNDO <op>` where op is `def`, `key` or `del` |

## Domain

* `id` is an integer in `1..9999`; `name` is 1..24 chars of `a-z`, `0-9`, `_`, `-`,
  starting with `a-z`.
* `kind` is one of `char`, `prop`, `scene`, `fx`.
* `frame` is an integer in `0..100000`; `x` and `y` are integers in `-1000000..1000000`.
* `ease` is one of `linear`, `easein`, `easeout`.
* A track holds at most 128 keyframes with distinct frames, at most 256 tracks exist.
* Sampling clamps outside the keyframe span. Inside a segment with progress
  `num/den = (f - fa) / (fb - fa)`:
  * `linear`: `p = num / den`
  * `easein`: `p = num^2 / den^2`
  * `easeout`: `p = (den^2 - (den-num)^2) / den^2`
  Coordinates use truncation toward zero: `sign(v) * (abs(v) // pden)`.
* Track motion is the integer sum of `|dx| + |dy|` over adjacent keyframes.
* `LIST` sorts by name ascending, then id ascending. `RANK` sorts by motion
  descending, then id ascending, and clamps `k` to the track count.
* `UNDO` rolls back the most recent `DEF`, `KEY` or `DEL` (history depth 200).

## Error codes

`ERR CMD`, `ERR ARG`, `ERR TYPE`, `ERR ID`, `ERR NAME`, `ERR KIND`, `ERR DUP`,
`ERR FULL`, `ERR NOTFOUND`, `ERR FRAME`, `ERR RANGE`, `ERR EASE`, `ERR NOKEY`,
`ERR EMPTYHIST`.
