# SportsPlayer_Connect — CLI Engine Specification

Deterministic, turn-based matchmaking engine. Reads commands from stdin, writes
results to stdout. Blank lines and lines whose first non-space character is `#`
are ignored. `QUIT` or EOF ends the run with exit code 0. Every malformed
request prints a single `ERR <CODE>` line and the engine keeps running.

## State

* Players (capacity 200): `id`, `sport` (upper-case, 1..8 letters), `skill` (1..10),
  availability window `[start, end)` in integer minutes (`0 <= start < end <= 1440`),
  and `games` (number of booked sessions the player still holds).
* Sessions (capacity 400): auto-incrementing `sid` starting at 1, two player ids,
  `[start, end)` in minutes.
* History: LIFO stack of inverse actions (capacity 600, oldest dropped when full).

## Commands

| Command | Form | Success output |
|---|---|---|
| ADD | `ADD <id> <sport> <skill> <start> <end>` | `OK ADDED <id>` |
| UPDATE | `UPDATE <id> skill <v>` / `UPDATE <id> sport <s>` / `UPDATE <id> window <start> <end>` | `OK UPDATED <id> <field>` |
| DEL | `DEL <id>` | `OK DELETED <id> <cancelled_sessions>` |
| FIND | `FIND <id> <k>` (1 <= k <= 10) | `FIND <n>` then `<rank> <id> <score> <overlap> <gap>` lines, or `OK NONE` |
| BOOK | `BOOK <id_a> <id_b> <start> <end>` | `OK BOOKED <sid>` |
| UNDO | `UNDO` | `OK UNDO <ADD|UPDATE|DEL|BOOK>` |
| STATS | `STATS` | eight report lines (below) |

`id`: 1..12 chars, ASCII letters, digits or `_`. Sport is normalized to upper case.
Integers are parsed strictly (optional leading `+`/`-`, then digits only).

## Validation order and error codes

* ADD: `BAD_ARG` (arity/int range), `BAD_ID`, `BAD_SPORT`, `BAD_WINDOW` (start >= end),
  `DUP_ID`, `CAPACITY`.
* UPDATE: `BAD_ARG`, `NO_ID`, `BAD_FIELD`, then the per-field checks as in ADD.
* DEL: `BAD_ARG`, `BAD_ID`, `NO_ID`. Deleting a player cancels every session that
  involves them; a later `UNDO DEL` restores the profile with `games = 0`
  because those sessions stay cancelled.
* BOOK: `BAD_ARG`, `BAD_ID`, `SAME_ID`, `BAD_WINDOW`, `NO_ID` (first a, then b),
  `SPORT_MISMATCH`, `AVAILABILITY` (either window must fully cover the slot),
  `CONFLICT` (slot overlaps a session of either player), `CAPACITY`.
* FIND: `BAD_ARG` (arity or k out of 1..10), `NO_ID`.
* UNDO: `EMPTY_HISTORY` when the stack is empty.
* Any unknown verb (including wrong case-insensitive match failure): `UNKNOWN_CMD`.

## Match score (FIND)

Candidates share the target's sport, are not the target, and have
`overlap > 0` where `overlap = min(end_a, end_b) - max(start_a, start_b)`.
`gap = abs(skill_a - skill_b)`, `score = overlap * 2 + (10 - gap) * 100`.
Ordering: score desc, overlap desc, gap asc, id ascending lexicographic
(byte-wise). Only the first `k` rows are printed with rank starting at 1.

## STATS report (exactly these lines, in order)

```
PLAYERS <count>
SESSIONS <count>
MINUTES <sum of session durations>
AVG_SKILL <floor mean, 0 when empty>
MEDIAN_SKILL <lower median = sorted[(n-1)//2], 0 when empty>
PAIRS <unordered same-sport pairs with overlap > 0>
TOP_SPORT <sport> <count>   (dash and 0 when no players; count ties broken by lexicographic sport)
ACTIVE <players with games > 0>
```

All arithmetic is exact integer arithmetic; there is no floating point output.
