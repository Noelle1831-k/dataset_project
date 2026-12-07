# File Size Analyzer — CLI Specification

Headless line-protocol engine (stdin -> stdout). Blank lines are ignored.
`QUIT` or EOF terminates with exit code 0. Every malformed request prints a
single `ERR <CODE>` line and the session continues.

## State
- Tracked files: `id` (token, 1..16 chars of `[A-Za-z0-9_.-]`), `size` (bytes,
  integer `0..10^12`), `path` (token, 1..200 chars of `[A-Za-z0-9._/-]`).
- `ext` is derived from the basename: text after the last `.` when the dot is
  not the first character, lowercased; otherwise `(none)`.
- Capacity defaults to 100000 records and can be changed with `CAP`.
- History is an unbounded stack of mutation actions.

## Commands
| Command | Output | Errors |
|---|---|---|
| `ADD <id> <size> <path>` | `OK ADD <id> <size>` | MISSING_ARG, BAD_ARG, DUP_ID, FULL |
| `UPDATE <id> <size>` | `OK UPDATE <id> <size>` | MISSING_ARG, BAD_ARG, NO_ID |
| `DEL <id>` | `OK DEL <id> <size>` | MISSING_ARG, BAD_ARG, NO_ID |
| `UNDO [n]` | `OK UNDO <n>` + `<ACTION> <id> <size>` lines | BAD_ARG, EMPTY_HISTORY |
| `GET <id>` | `OK <id> <size> <path>` | MISSING_ARG, BAD_ARG, NO_ID |
| `LIST <min> <max>` | `OK <count>` + `<id> <size> <path>` lines | MISSING_ARG, BAD_ARG, BAD_RANGE |
| `TOP <k>` | `OK <k>` + `<id> <size> <path>` lines | MISSING_ARG, BAD_ARG |
| `STATS` | `OK count=<n> total=<t> mean=<m> median=<md> max=<mx> min=<mn>` | — |
| `EXT` | `OK <n>` + `<ext> <count> <total>` lines | — |
| `CAP <n>` | `OK CAP <n>` | MISSING_ARG, BAD_ARG |
| `QUIT` | (no output, exit 0) | — |

## Ordering
- `LIST` / `TOP`: size descending, then `id` ascending (byte-wise order).
- `EXT`: total bytes descending, then extension ascending.

## Aggregates
All arithmetic is exact integer arithmetic. `mean = total // count`,
`median` = middle value for odd counts, `(a + b) // 2` for even counts.
Empty state yields `count=0 total=0 mean=0 median=0 max=0 min=0`.

## UNDO semantics
`UNDO` pops `n` actions (default 1) in LIFO order. If fewer than `n` actions
exist the command fails with `EMPTY_HISTORY` and nothing changes. Undoing
`ADD` removes the record, undoing `UPDATE` restores the previous size,
undoing `DEL` restores the removed record. Recorder output lists the restored
action name, the record id and the size that is valid after the undo (for an
undo of `ADD` this is the removed size).
