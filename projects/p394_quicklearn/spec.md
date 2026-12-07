# QuickLearn — line protocol specification

QuickLearn keeps a library of concise study summaries ("cards"). Each card has a
unique id, a category, a difficulty level 1..5, an estimated reading time in
minutes, a quality score 0..100 and a free-text title. All arithmetic is exact
integer arithmetic; numbers are never rounded with floating point.

## Input protocol
One command per line, tokens separated by whitespace. Blank lines are ignored.
`EOF` or a line `QUIT` terminates the process with exit code 0. Every invalid
line prints a single diagnostic of the form `ERR <CODE>` and never terminates
the session.

Cards are limited to 3000 entries. Ids/categories are ASCII alphanumeric plus
`_` and `-` (ids only), at most 24 characters. Titles are the remaining tokens
joined by single spaces.

## Commands
- `ADD <id> <category> <difficulty> <minutes> <score> <title...>`
  Creates a card. `OK <id> <count>`; `ERR DUP` if the id exists, `ERR CAP`
  when the library is full.
- `UPD <id> <difficulty> <minutes> <score> [title...]`
  Updates metrics and optionally the title. `OK <id> <count>`;
  `ERR MISSING` when the id is unknown.
- `DEL <id>` — removes the card. `OK <id> <count>`; `ERR MISSING` if unknown.
- `TOP <k> <category|*> [min_score]`
  Ranked scan: keeps cards of the given category (or all) whose score is at
  least `min_score` (default 0), then ranks them by score descending, minutes
  ascending, id ascending. Prints `TOP <m>` followed by `CARD <pos> <id>
  <score> <minutes> <category>` for the first `k` entries (k >= 1; when fewer
  cards match, all of them are printed).
- `PLAN <budget_minutes>`
  Greedy study plan: cards are ordered by value density
  `density = score * 1000 // minutes` descending, then score descending, then
  minutes ascending, then id ascending. Walking that order, a card is picked
  whenever it still fits the remaining budget. Prints `PLAN <used_minutes>
  <total_score> <count>` then `PICK <id> <minutes> <score>` per pick.
- `STATS` — aggregate report. Prints
  `STATS <count> <total_minutes> <mean_score> <median_score>` where the mean is
  `total_score // count` (0 when empty) and the median is the lower median
  (ascending scores, index `(count-1)//2`, 0 when empty); then
  `DIFF <d1> <d2> <d3> <d4> <d5>` with difficulty histogram counts; then
  `CATS <n>` and one `CAT <category> <count> <total_minutes>` line per
  category in ascending lexicographic order.
- `UNDO` — restores the state captured before the most recent successful
  ADD/UPD/DEL. Prints `OK UNDO <count>`; `ERR EMPTY` when no snapshot remains.
  Up to 32 snapshots are retained (oldest dropped first).

## Error codes
`ERR SYNTAX` (wrong number of tokens), `ERR ARG` (non-integer, out of range or
malformed identifier), `ERR CMD` (unknown command), `ERR DUP`, `ERR MISSING`,
`ERR CAP`, `ERR EMPTY`. Diagnostics go to stdout and exit code stays 0.

## Example
```
ADD a1 math 2 30 88 Fractions and ratios
ADD a2 math 1 10 70 Place value
ADD b1 bio 3 45 91 Cell organelles
TOP 2 *
PLAN 40
STATS
UNDO
```
```
OK a1 1
OK a2 2
OK b1 3
TOP 2
CARD 1 b1 91 45 bio
CARD 2 a1 88 30 math
PLAN 30 158 2
PICK a2 10 70
PICK a1 30 88
STATS 3 85 83 88
DIFF 1 1 1 0 0
CATS 2
CAT bio 1 45
CAT math 2 40
OK UNDO 2
```
