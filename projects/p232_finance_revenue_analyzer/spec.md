# Finance Revenue Analyzer — CLI Specification

Headless line-protocol engine over `stdin`/`stdout`. One command per non-blank line,
tokens separated by ASCII whitespace. All money values are **integer cents**; every
computation is exact integer arithmetic (floor division on non-negative values only).
Blank lines are ignored. `QUIT` or end of input terminates with exit code `0`.
Unknown commands and invalid arguments print `ERR <CODE>` and never abort the session.

## State

Each revenue source: `id`, `category` (`product|service|subscription|other`),
`target` (cents, >= 0), `total` booked revenue (cents, >= 0), `count` of bookings.

## Commands

| Command | Arity | Success output |
|---|---|---|
| `SOURCE <id> <category> <target>` | 4 | `OK SOURCE <id>` (creates, or updates category+target in place) |
| `TARGET <id> <target>` | 3 | `OK TARGET <id>` |
| `BOOK <id> <amount>` | 3 | `OK BOOK <id>` |
| `UNBOOK <id> <amount>` | 3 | `OK UNBOOK <id>` |
| `UNDO` | 1 | `OK UNDO <original-op> <id>` |
| `GET <id>` | 2 | 5 lines: `SOURCE/CATEGORY/TOTAL/TARGET/BOOKINGS` |
| `LIST [category]` | 1–2 | `<id> <category> <total> <target>` per row, ids ascending; `NONE` if empty |
| `TOP <k>` | 2 | `<rank> <id> <total>`, revenue desc then id asc; `NONE` if empty |
| `STATS` | 1 | aggregate block (see below); `NONE` if empty |

`SOURCE` on an existing id keeps `total`/`count` and records an undo frame restoring
the previous category and target. `BOOK` adds amount and increments count. `UNBOOK`
subtracts amount (must not exceed `total`), decrements count with a floor of 0.
`UNDO` pops one frame and replays its inverse (a `SOURCE` creation removes the
source; a `BOOK` reverses revenue and count).

`STATS` emits, in order:
```
COUNT <n>
TOTAL <sum total>
TARGET <sum target>
GAP <total - target>
MEAN <total / n, floor>
MEDIAN <integer median of totals>
OVER <count total > target>
UNDER <count total < target>
MET <count total == target>
CAT <category> <sum total> <source count>   (one line per present category, name ascending)
BEST <category> <sum total>
```
`BEST` is the category with the highest summed total; ties resolve to the
lexicographically smallest category name.

## Error codes

- `ERR SYNTAX` — unknown command or wrong token count.
- `ERR ID` — identifier empty, > 24 chars, or containing non `[A-Za-z0-9_]`.
- `ERR CAT` — category not one of the four accepted names.
- `ERR RANGE` — non-integer, out-of-magnitude (`|v| > 9e15`), negative target / non-positive amount, or total overflow beyond 9e15.
- `ERR MISS` — unknown source id.
- `ERR STATE` — undo stack empty, `UNBOOK` exceeding booked total, or capacity exhausted.
- `ERR ARG` — `TOP` count not an integer in `1..10000`.
