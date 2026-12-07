# Video Scene Recognition Viewer (Model B)

A deterministic stdin/stdout engine for recognized video scenes. Each scene has an identifier,
millisecond start/end bounds, an integer recognition score in basis points, and a label.

## Commands
- `REGISTER id=<id> start=<ms> end=<ms> score=<0..10000> label=<tag>`
- `UPDATE id=<id> [start=<ms>] [end=<ms>] [score=<0..10000>] [label=<tag>]`
- `REMOVE id=<id>`
- `ROLLBACK n=<steps>` restores the state before the last successful mutations.
- `FILTER [min_score=<n>] [max_score=<n>] [label=<tag>] [sort=score|start|id] [order=asc|desc]`
- `LEADERBOARD k=<1..1000>`
- `REPORT`
- `EXIT` or `QUIT` or end-of-file ends the process.

Blank input lines are ignored. Every malformed request emits one `ERR <CODE>` line and the
process continues with exit status 0. Error codes are `SYNTAX`, `CMD`, `ARG`, `DUP`,
`NOTFOUND`, and `RANGE`. Identifiers and labels use ASCII alphanumerics, `_` and `-`.

## Semantics
Start is at least 0, end is greater than start, and both are capped at 1,000,000,000.
Scores are exact integers. Duration is `end - start`. Filter defaults are score range
0..10000, any label, start ascending. Leaderboard order is score descending, then start
ascending, then identifier ascending. Report values are integer floors; the 90th percentile
uses sorted index `ceil(0.9*n)-1`; an outlier is a score at least 2000 away from the mean.
Rollback restores pre-mutation snapshots, stops at the oldest frame, and is not itself undoable.
