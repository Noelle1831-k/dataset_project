# ThreatAnalyzer Protocol

ThreatAnalyzer is a deterministic stdin/stdout threat registry. Blank lines are ignored;
`QUIT` and EOF terminate with exit code 0. Invalid commands print one `ERR <CODE>` line.
Threat IDs are non-empty tokens (maximum 63 bytes). Severity is 1..5. Confidence is an
integer from 0..10000 basis points. Sources are single tokens. Statuses are `OPEN`,
`TRIAGED`, `MITIGATED`, and `CLOSED`, encoded internally as 0..3. At most 4096 threats may exist.

## Commands

- `ADD <id> <severity> <confidence> <source>` creates an OPEN threat.
  Errors: `ERR ARGS`, `ERR ID`, `ERR SEV_RANGE`, `ERR CONF_RANGE`, `ERR DUP_ID`, `ERR CAPACITY`.
- `UPDATE <id> <severity> <confidence>` changes numeric fields but preserves status.
  Errors: `ERR ARGS`, `ERR SEV_RANGE`, `ERR CONF_RANGE`, `ERR NOT_FOUND`.
- `TRIAGE <id> <status>` changes status to a different valid status.
  Errors: `ERR ARGS`, `ERR STATUS`, `ERR NOT_FOUND`, `ERR SAME_STATE`.
- `REMOVE <id>` deletes a threat. Errors: `ERR ARGS`, `ERR NOT_FOUND`.
- `UNDO` reverts the most recent successful ADD/UPDATE/TRIAGE/REMOVE action.
  Output is `OK UNDO <id>`. Errors: `ERR ARGS`, `ERR EMPTY_HISTORY`, `ERR CAPACITY`.
- `LIST <status|ALL> <minSeverity>` filters by status and minimum severity (1..5),
  sorts by ID ascending, then prints `LIST <count>` and one `id severity confidence status source`
  row per match. Errors: `ERR ARGS`, `ERR STATUS`, `ERR SEV_RANGE`.
- `RANK <k> <minConfidence>` selects confidence-qualified threats (minimum 0..10000),
  sorts by severity descending, confidence descending, then ID ascending, and prints
  `RANK <shown>` followed by rows `id severity confidence source`. Errors: `ERR ARGS`,
  `ERR K_RANGE`, `ERR CONF_RANGE`.
- `STATS` prints `STATS <total> <open> <high> <avgSevX100> <avgConf> <medianConf>`.
  `high` counts severity >= 4 and confidence >= 8000. Averages use non-negative integer
  floor division; the median floors the two central values for even cardinality. Empty state prints zeros.

Successful mutations print `OK <COMMAND> <id>` except UNDO, which includes the reverted ID.
Invalid input never crashes the process and always exits 0.
