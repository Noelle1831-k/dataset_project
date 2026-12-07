# SportsStats App — CLI Protocol Specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Tokens are whitespace separated; commands are case sensitive uppercase words.

## State
- At most 100 players, at most 40 match records per player.
- Player id range 1..999999. Match id range 1..999999.
- Metric values (points / minutes / assists) range 0..100000.
- Identifiers (name / team / role) are 1..16 chars of `[A-Za-z0-9_-]`.

## Commands
| Command | Output |
|---|---|
| `INIT` | `OK INIT` — clears players, records and undo history |
| `ADD pid name team role` | `OK ADD pid` |
| `RECORD pid match points minutes assists` | `OK RECORD pid match points` (replaces same pid+match) |
| `DEL pid` | `OK DEL pid` |
| `UNDO` | `OK UNDO ACTION` — restores state before the last ADD/RECORD/DEL |
| `SHOW pid` | `PLAYER pid name team role` then `REC match points minutes assists` lines, match ascending |
| `LIST [team]` | `LIST n` then `P pid name team role` lines, pid ascending |
| `RANK metric k` | `RANK n` then `R pos pid value` lines; metric in points/minutes/assists/eff |
| `STATS [team]` | `STATS players records totalPts totalMin totalAst meanPts medianPts maxPts minPts` |
| `QUIT` | `OK QUIT` then exit 0 |

`eff = points*2 + assists*3 + minutes/10` (integer floor on non-negative sums).
`meanPts = totalPts / records` (integer floor, 0 when no records).
`medianPts` is the lower median of all recorded point values (0 when no records).
Ranking sorts by metric descending, then player id ascending; `k` is clamped to player count.
Undo history holds at most 50 snapshots.

## Errors (always exit 0)
`ERR CMD` unknown command, `ERR ARG` bad arity/type/range/identifier,
`ERR DUP_ID`, `ERR CAPACITY`, `ERR NO_ID`, `ERR NO_UNDO`, `ERR METRIC`.
