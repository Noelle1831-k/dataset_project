# Profiler Assistant — Line Protocol Specification

Headless profiler engine. Reads whitespace-separated commands from stdin, writes
results to stdout. Blank lines are ignored, `QUIT` and EOF both exit with code 0.
All numbers are integers; there is no floating point anywhere.

## State

A session owns a call-tree of frames. Each frame stores `self_ms` (time spent
directly in that code region) plus accumulated `cpu_ms`, `mem_kb`, `io_ops`
samples recorded later. Frames reference a parent frame by id; `-1` means root.
Each session keeps an unbounded undo stack of inverse actions.

## Commands

| Command | Syntax | Success output |
| --- | --- | --- |
| OPEN | `OPEN <sid> <name>` | `OK OPEN <sid> <name>` |
| FRAME | `FRAME <sid> <fid> <pid> <name> <self_ms>` | `OK FRAME <fid>` |
| REC | `REC <sid> <fid> <cpu_ms> <mem_kb> <io_ops>` | `OK REC <fid> <cpu_total>` |
| DEL | `DEL <sid> <fid>` | `OK DEL <deleted_count>` |
| LIST | `LIST <sid> <min_self> <max_self>` | `LIST <count>` then `F ...` rows |
| RANK | `RANK <sid> <k> <metric>` | `RANK <metric>` then `R <pos> <fid> <value>` |
| STATS | `STATS <sid>` | `STATS <count> <sum_self> <mean> <median> <max_self> <max_depth> <sum_mem> <sum_io>` |
| HOT | `HOT <sid>` | `HOT <fid> <inclusive> <depth>` |
| UNDO | `UNDO <sid>` | `OK UNDO <kind>` |

Ranges: `fid` 0..1000000, `self_ms` 0..100000, `cpu_ms` 0..100000,
`mem_kb` 0..1000000, `io_ops` 0..100000, `k` 1..1000.
`metric` is one of `self`, `cpu`, `mem`, `io`, `inclusive`.

## Semantics

- `FRAME`: parent must be `-1` or an existing frame id, and `fid` must be new.
- `REC`: adds to the frame's existing counters, never overwrites.
- `DEL`: removes the frame and every descendant; reports how many disappeared.
- `LIST`: inclusive range filter on `self_ms`, sorted by `self_ms` descending
  then `fid` ascending.
- `RANK`: descending by the chosen metric, ties broken by ascending `fid`,
  truncated to `k` rows (or fewer when the session is smaller).
  `inclusive` = sum of `self_ms` over the ancestor chain including the frame.
- `STATS`: `mean` is floor division `sum_self // count`; `median` is the lower
  median (sorted ascending, index `(count-1)//2`); `max_depth` is 1 for a root
  frame. An empty session reports `STATS 0 0 0 0 0 0 0 0`.
- `HOT`: frame with the largest inclusive time, ties by ascending `fid`.
  An empty session reports `HOT -1 0 0`.
- `UNDO`: reverts the most recent mutation of that session (`FRAME`, `REC`,
  `DEL`, in the inverse form) and names its kind. An empty stack is an error.

## Errors

Invalid input prints `ERR <CODE>` and never aborts the process:

`BAD_CMD`, `ARGS`, `NUM`, `RANGE`, `NO_SESSION`, `EXISTS`, `DUP_FRAME`,
`NO_PARENT`, `NO_FRAME`, `METRIC`, `EMPTY_UNDO`.

Order of checks: command name, argument count, numeric parsing, then domain
validation (session existence before frame existence, etc.).
