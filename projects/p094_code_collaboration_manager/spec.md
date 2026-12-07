# Code Collaboration Manager — line protocol spec

All input is read line by line from stdin. Blank lines are ignored. Every command
prints exactly one status line (or a short block) on stdout and exits 0. Errors
print `ERR <CODE>` and never abort the session.

## Commands

| Command | Meaning |
| --- | --- |
| `DEV <id> <name> <skill>` | register a developer (skill 1..10, unique id, unique name) |
| `FILE <fid> <path> <owner> <lines>` | register a code file owned by an existing dev (lines >= 1, unique path) |
| `OPEN <fid> <dev>` | acquire the edit lock of a file at its current version |
| `EDIT <fid> <dev> <start> <end> <newlines>` | queue a replacement patch over the 1-based inclusive line span |
| `COMMIT <fid> <dev>` | merge queued patches (interval coalescing) and publish a new version |
| `UNDO` | revert the most recent DEV / FILE / COMMIT transition |
| `QUERY <fid>` | print file metadata, version and lock holder |
| `REVIEW <fid>` | deterministically pick two reviewers (skill desc, load asc, id asc) |
| `TOP <k>` | rank developers by commits desc, lines changed desc, id asc |
| `FIND <text>` | list files whose path contains the text, sorted by path then id |
| `STATS` | aggregate counters, integer mean/median of file sizes, churn basis points |

## Patch merging

Patches are sorted by `(start, end, seq)` and coalesced into clusters. A cluster
covers `[min start, max end]` and its replacement line count is the sum of the
`newlines` of every patch inside it. The size delta is
`sum(newlines) - sum(cluster span lengths)`. A commit that would drive a file
below one line is rejected with `ERR RANGE` and leaves the state untouched.

## Numeric rules

Pure integer arithmetic: `mean = total // count`, `median` is the lower/average
integer median, and `churn` is reported in basis points (`lines_changed * 10000
// total_lines`). No floating point is used anywhere, so all four language ports
are bit-for-bit identical.

## Error codes

`ERR SYNTAX` (wrong shape), `ERR ARG` (bad token/value), `ERR NOTFOUND`,
`ERR DUP`, `ERR BUSY` (locked by another dev), `ERR LOCK` (no session for that
dev), `ERR RANGE` (value out of range), `ERR EMPTY` (undo stack empty),
`ERR NOCAND` (no reviewer candidate), `ERR FULL` (registry capacity reached).
