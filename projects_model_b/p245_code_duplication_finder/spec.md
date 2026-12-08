# Code Duplication Finder — line protocol

Each source file is modeled as an ordered stream of normalized one-token-per-line
symbols. Tokens are `[a-z0-9_]+` (1..16 chars, max 64 per file). File keys are
`[a-z0-9][a-z0-9_.-]{0,31}`; at most 40 files.

A **duplicate block** is a maximal common contiguous token run of length >= the
scan minimum (default 3, range 2..32) shared by two distinct files. Lines are
1-based token positions. Detection compares files in ascending name order and
scans start positions ascending, so results are fully deterministic.

## Commands

    REGISTER file=<key> tokens=<t1,t2,...>
    UPDATE file=<key> tokens=<t1,t2,...>
    REMOVE file=<key>
    SCAN [minlen=<2..32>]
    FILTER file=<key> [minlen=<2..32>]
    REPORT [top=<1..50>]
    ROLLBACK n=<1..256>
    METRICS
    EXIT | QUIT            (EOF also exits; blank lines are ignored)

Arguments are `key=value`, any order, duplicate/unknown keys rejected. All
state mutations invalidate the stored scan; `FILTER`/`REPORT`/`METRICS` before
a `SCAN` reply `ERR NO_SCAN`. `ROLLBACK` reverts the last N mutations by
replaying inverse journal entries (journal depth capped at 256).

## Replies (exact)

    OK REGISTER file=<key> tokens=<n>
    OK UPDATE file=<key> tokens=<n>
    OK REMOVE file=<key>
    OK SCAN files=<n> pairs=<p> blocks=<b> truncated=<0|1>
    OK FILTER file=<key> minlen=<m> blocks=<shown>
    OK REPORT top=<k> blocks=<shown> total=<all>
    OK ROLLBACK reverted=<n> remaining=<m> files=<f>
    OK METRICS files=<n> tokens=<n> blocks=<b> dup_tokens=<d> rate=<bps> mean=<q2> median=<q2> p95=<q2> maxlen=<x> files_hit=<h>
    BLOCK len=<len> a=<file>:<line> b=<file>:<line> first=<token>

`mean`, `median` and `p95` are scaled by 100 (two decimals, integer floor).
`rate` is duplication basis points `dup_tokens*10000 // tokens` clamped to
10000. p95 uses the nearest-rank index `(95*n+99)//100 - 1`. Blocks are ordered
by length descending, then `a` name, `a` line, `b` name, `b` line ascending.

Errors (always exit code 0, one line): `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`,
`ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR EMPTY`, `ERR NO_SCAN`.
