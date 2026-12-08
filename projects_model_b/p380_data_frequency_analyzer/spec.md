# Data Frequency Analyzer (Model-B cohort)

Deterministic `stdin -> stdout` line protocol. One command per line, tokens
separated by arbitrary whitespace. Blank lines are ignored. `EXIT` / `QUIT`
or EOF terminates with exit code 0. Every invalid input emits exactly one
`ERR <CODE>` line and the session continues; no command ever crashes.

## State

A registry of at most 32 datasets. A dataset has an id, a label, a creation
sequence, and at most 1000 integer observations. Observations are signed
values in `[-1000000000, 1000000000]`.

Dataset ids: `[a-z0-9_-]`, 1..16 chars. Labels: `[A-Za-z0-9_.:-]`, 1..24 chars.
Mutation history is kept as an undo stack of full pre-mutation snapshots;
`revision` counts net applied mutations and `journal` is the undo depth.

## Commands

| Command | Reply |
| --- | --- |
| `REGISTER <id> <label>` | `OK REGISTER ds=<id> label=<label>` |
| `ADD <id> <value>` | `OK ADD ds=<id> value=<v> n=<n>` |
| `FREQ <id>` | `FREQ ds=<id> rows=<distinct>` then `ROW value=<v> count=<c>` |
| `LEADERBOARD <id> <k>` | `LEADERBOARD ds=<id> k=<k>` then `RANK rank=<r> value=<v> count=<c> share10000=<s>` |
| `STATS <id>` | `STATS ds=<id> n=<n> distinct=<d> sum=<s> mean100=<m> median100=<md> mode=<mv> min=<mn> max=<mx>` |
| `FILTER <id> <lo> <hi>` | `FILTER ds=<id> lo=<lo> hi=<hi> in=<i> below=<b> above=<a> ratio10000=<r>` |
| `ROLLBACK <n>` | `ROLLBACK undone=<u> version=<v>` |
| `INSPECT <id>` | `INSPECT ds=<id> label=<l> n=<n> distinct=<d> created=<c> version=<v> journal=<j> last=<op>` |

`FREQ` and `LEADERBOARD` order rows by count descending, then value ascending.
`LEADERBOARD` `k` is 1..64, clamped to the number of distinct values; `rank`
starts at 1. `STATS` mode ties resolve to the smallest value. `FILTER` counts
values below `lo`, inside `[lo, hi]`, and above `hi`; `ratio10000` is the
in-range share in basis points.

All integer division truncates toward zero; basis-point ratios use non-negative
values only, so every language computes bit-identical results.

## Error codes

`ERR SYNTAX` (wrong arity / empty), `ERR UNKNOWN` (unknown verb),
`ERR BAD_ARG` (bad id, label, integer or out-of-range scalar),
`ERR RANGE` (lo > hi, k outside 1..64), `ERR DUP_ID`, `ERR NO_ID` (unknown
dataset), `ERR EMPTY` (statistical query on a dataset with no observations),
`ERR LIMIT` (capacity exceeded).
