# ThreatHunter CLI Specification

ThreatHunter is a deterministic, stateful threat registry. It reads one command per
line from stdin, writes canonical lines to stdout, ignores blank lines, and exits with
code 0 on `EXIT`, `QUIT`, or EOF. Every invalid command produces an `ERR <CODE>` line
and processing continues.

## Entity

Each threat record has these fields:

- `id`: 1..24 ASCII alphanumeric, `_` or `-`
- `severity`: integer 1..5
- `confidence`: integer 0..100
- `status`: `OPEN`, `INVESTIGATING`, `MITIGATED`, or `CLOSED`
- `source`: 1..32 ASCII alphanumeric or one of `-_.:/@`
- `host`: 1..32 ASCII alphanumeric or one of `-_.:/@`
- `risk`: derived integer `severity * 200 + confidence`

Records are unique by id. All command arguments are whitespace-separated `key=value`
tokens. Keys are case-sensitive; command verbs are uppercase.

## Commands

### REGISTER id=.. severity=.. confidence=.. source=.. host=.. [status=..]
Creates a record. Default status is `OPEN`. Output:
`OK REGISTER id=<id> risk=<risk> status=<status> total=<registry size>`.
Duplicate id: `ERR DUP_ID`; missing or invalid arguments: `ERR BAD_ARG`.

### UPDATE id=.. [severity=..] [confidence=..] [status=..] [source=..] [host=..]
Changes one or more fields. Output:
`OK UPDATE id=<id> risk=<risk> status=<status> total=<size>`.
Unknown id: `ERR NOT_FOUND`; no changes: `ERR BAD_ARG`.

### REMOVE id=..
Deletes a record. Output: `OK REMOVE id=<id> total=<size>`.
Unknown id: `ERR NOT_FOUND`.

### ROLLBACK [steps=..]
Pops prior mutations and restores their before-state. `steps` defaults to 1 and must
be within 1..100 and no larger than journal depth. Output:
`OK ROLLBACK steps=<n> total=<size>`. No history or too many steps: `ERR EMPTY`.

### FILTER [severity_min=..] [severity_max=..] [confidence_min=..]
`[confidence_max=..] [status=..] [source=..] [host=..] [sort=..] [limit=..]`

Filters are inclusive. Sort is one of `id_asc`, `id_desc`, `risk_asc`, `risk_desc`,
`confidence_asc`, `confidence_desc`, `severity_asc`, `severity_desc`; default
`id_asc`. Non-id sorts break ties by id ascending. Limit defaults to 100 and accepts
0..1000. Output starts with `FILTER count=<returned>`, followed by one `THREAT ...`
line per record.

### LEADERBOARD [top=..]
Ranks records by risk descending, then id ascending. Top defaults to 3 and accepts
1..20. Output starts with `LEADERBOARD count=<n>`, followed by `RANK <rank> id=<id>
risk=<risk> severity=<severity> confidence=<confidence>`.

### REPORT [id=..]
Without arguments, output one summary line:
`REPORT total=.. open=.. investigating=.. mitigated=.. closed=.. avg_confidence=..
median_confidence=.. p90_confidence=.. total_risk=.. max_risk=..`.
With `id`, output the matching `THREAT ...` detail line. Unknown id: `ERR NOT_FOUND`.

## Errors

All errors exit code 0. Codes: `SYNTAX` (unknown verb or malformed token), `BAD_ARG`
(invalid/unknown/missing argument or out-of-range value), `NOT_FOUND`, `DUP_ID`,
`EMPTY`.

## Determinism

No clock, randomness, network, external files, floating point, or locale-sensitive
formatting. Median for an even count is floor of the two middle values. The 90th
percentile uses nearest-rank index `floor(90 * (n - 1) / 100)` on the sorted
confidence array, and is 0 when empty. Mean confidence uses integer floor division.
