# Duplicate File Finder (Model B)

A headless inventory engine for duplicate-file analysis. Commands are read from
standard input, one per line, and results are written to standard output. Blank
lines are ignored. `EXIT` or `QUIT` writes a final line and exits with status 0.
All diagnostics are `ERR <CODE>` and also exit successfully.

## Protocol

- `INDEX id=<id> name=<name> size=<bytes> hash=<8hex> [path=<path>]`
- `UPDATE id=<id> [name=<name>] [size=<bytes>] [hash=<8hex>] [path=<path>]`
- `REMOVE id=<id>`
- `REPORT [mode=groups|stats] [top=<1..20>]`
- `FILTER [min_size=<bytes>] [max_size=<bytes>] [name=<name>] [prefix=<text>] [hash=<8hex>] [limit=<1..50>]`
- `ROLLBACK steps=<0..1000>`
- `EXIT` / `QUIT`

Keys are case-insensitive. A token without `=` is a syntax error. Values may not
contain whitespace. Identifiers use ASCII letters, digits, `_` and `-` (1..16
characters). Names use ASCII letters, digits, `.`, `_` and `-` (1..32). Paths
begin with `/` and use ASCII letters, digits, `/`, `.`, `_`, `-` (1..80).

## Semantics

Two active files are duplicates when their `size` and `hash` are identical.
A group has at least two members. Groups are ordered by reclaimable bytes
descending (`size * (count - 1)`), then size descending, then hash ascending.
Within a group files are ordered by name, path, and id ascending. The first file
is reported as `keep`. `REPORT top` limits displayed groups; the summary always
counts every group. `REPORT` defaults to groups, `top=5`.

`FILTER` matches active records inclusively and sorts by size descending, then
name ascending, then id ascending. It defaults to `limit=20`; its header reports
both matches and shown rows.

`UPDATE` and `REMOVE` require an existing id. Every successful state mutation
records a pre-change snapshot. `ROLLBACK steps=N` restores up to N snapshots,
newest first, capped by available history. The result reports the restored count.

`REPORT mode=stats` emits integer-only statistics: mean size (floor), median
size, p90 size, outlier count (size greater than twice the integer mean), and
duplicate rate in basis points. This avoids floating-point parity hazards.

## Errors

- `ERR SYNTAX` malformed command or token
- `ERR ARG` missing, unknown, malformed, or out-of-range argument
- `ERR NOT_FOUND` absent record
- `ERR DUPLICATE` identifier already active
- `ERR EMPTY` rollback requested with no history
- `ERR RANGE` inverted numeric range or invalid limit/top
