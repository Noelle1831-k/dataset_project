# Language Practice Scheduler (p381)

A headless, deterministic line-protocol engine that organizes language practice
sessions. Every command reads one line from stdin and prints zero or more lines
to stdout. Blank lines are ignored; `QUIT` or end of input stops the engine with
exit code 0. All arithmetic is exact non-negative integer arithmetic.

## Data model

A session has `id` (unique, 1..32 chars of `[A-Za-z0-9_-]`), `skill` (1..24
letters), `minutes` (target practice minutes, 1..1440), `priority` (1..5),
`logged` (accumulated minutes, starts at 0, capped at 100000).

## Commands

| Command | Form | Success output |
|---|---|---|
| ADD | `ADD <id> <skill> <minutes> <priority>` | `OK ADD <id>` |
| LOG | `LOG <id> <minutes>` | `OK LOG <id> <logged>` |
| UPD | `UPD <id> <minutes> <priority>` | `OK UPD <id> <minutes> <priority>` |
| DEL | `DEL <id>` | `OK DEL <id>` |
| UNDO | `UNDO` | `OK UNDO <id>` (affected session id) |
| QUERY | `QUERY <skill> [min_priority]` | `LIST <n>` then `ROW ...` lines |
| PLAN | `PLAN <budget>` | `PLAN <used> <n>` then `PICK ...` lines |
| RANK | `RANK <k>` | `RANK <n>` then `R <pos> <id> <score>` lines |
| STATS | `STATS` | `STATS <count> <target> <logged> <pct> <avgpri> <median>` |

### Semantics

- `ADD`: reject duplicate ids with `ERR DUP`. Non-positive or unparsable
  numbers are errors; out-of-range numeric values use `ERR RANGE`.
- `LOG`: adds minutes to `logged`, capped at 100000. Unknown id -> `ERR NOTFOUND`.
- `UPD`: replaces target minutes and priority. Unknown id -> `ERR NOTFOUND`.
- `DEL`: removes the session; unknown id -> `ERR NOTFOUND`.
- `UNDO`: reverts the most recent successful mutation (ADD, LOG, UPD, DEL),
  up to a 256 entry history. Empty history -> `ERR NO_UNDO`.
- `QUERY`: lists sessions whose skill equals the given skill (case sensitive),
  optionally filtered by `priority >= min_priority`. Rows are ordered by
  priority descending, then minutes ascending, then id ascending.
- `PLAN`: greedy selection over all sessions ordered by priority descending,
  minutes ascending, id ascending. A session is picked when it still fits the
  remaining budget; otherwise it is skipped (later smaller sessions may fit).
- `RANK`: score = `floor(logged * 10000 / minutes)` basis points. Ranking is
  score descending, then minutes descending, then id ascending; only the first
  `k` sessions are printed with 1-based positions.
- `STATS`: count, sum of target minutes, sum of logged minutes, integer percent
  `floor(logged*100/target)` (0 when target is 0), integer average priority
  `floor(sum/count)` (0 when count is 0), and the lower integer median of target
  minutes (0 when count is 0).

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`, `ERR NO_UNDO`.
Every error is printed on its own line and the process still exits 0.
