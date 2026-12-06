# p367_medical_condition_tracker_lite — Spec

Headless line-protocol CLI. Reads stdin lines, writes stdout lines. Blank lines ignored.
`QUIT` or EOF exits with code 0. All errors print `ERR <CODE>` and exit code stays 0.

## State
A tracked condition record:
- `id` — positive integer, unique, never reused.
- `name` — single token, `[A-Za-z0-9_]+`, ≤ 40 chars.
- `severity` — integer 0..10 inclusive.
- `duration` — integer 0..100000 minutes inclusive.
- `symptom` — single token, same charset as name.
- `status` — `ACTIVE` or `RESOLVED` (default ACTIVE).

A symptom log entry attached to a condition:
- `cid` (condition id), `severity` 0..10, `duration` 0..100000, `symptom` token.

## Commands

### ADD <name> <severity> <duration> <symptom>
Creates condition with next id starting at 1. Prints `OK <id>`.
Errors: `ERR ARGS` (wrong token count), `ERR NAME` (bad name), `ERR RANGE` (numeric out of
range or non-integer), `ERR SYMPTOM` (bad symptom token), `ERR DUP` (name already tracked).

### LOG <id> <severity> <duration> <symptom>
Appends a log entry to the condition and, when the condition is ACTIVE, updates the
condition's current severity/duration/symptom to the logged values.
Prints `OK <id> <logcount>`.
Errors: `ERR ARGS`, `ERR ID` (unknown id), `ERR RANGE`, `ERR SYMPTOM`.

### UPDATE <id> <severity> <duration>
Updates severity and duration of an existing condition. Status unchanged.
Prints `OK <id>`.
Errors: `ERR ARGS`, `ERR ID`, `ERR RANGE`.

### RESOLVE <id>
Marks a condition RESOLVED. Idempotent (prints OK for already resolved).
Prints `OK <id>`. Errors: `ERR ARGS`, `ERR ID`.

### DEL <id>
Deletes condition and its logs. Prints `OK <id>`.
Errors: `ERR ARGS`, `ERR ID`.

### LIST [ACTIVE|RESOLVED|ALL]
Lists conditions in ascending id order: `<id> <name> <severity> <duration> <status> <logcount>`,
then a final line `COUNT <n>`. Default filter is ACTIVE.
Errors: `ERR ARGS` (more than 1 token or bad filter).

### RANK <k> [ACTIVE|RESOLVED|ALL]
Ranks conditions by descending severity, then descending duration, then ascending id.
Prints one line per selected row up to k: `<rank> <id> <name> <severity> <duration>`,
then `COUNT <n>` where n is rows printed. `k` must be 1..1000.
Errors: `ERR ARGS`, `ERR RANGE`, `ERR FILTER`.

### STATS [ACTIVE|RESOLVED|ALL]
Prints aggregate stats in this fixed order:
`TOTAL <n>`, `ACTIVE <n>`, `RESOLVED <n>`, `LOGS <n>`, `SEV_SUM <n>`, `SEV_MAX <n>`,
`SEV_MIN <n>`, `SEV_MEAN <floored int>`, `DUR_SUM <n>`, `DUR_MEAN <floored int>`,
where `LOGS` counts log entries on the selected rows and all sums/means are over the
selected rows (0 for every numeric field when the selection is empty),
`TOP <id> <name>` — top by severity desc, duration desc, id asc among the filter;
`TOP` prints `TOP - -` when filter selection is empty. Mean is integer floor division.
Errors: `ERR ARGS`, `ERR FILTER`.

### TREND <id> [n]
Chronological (log order) severity series of a condition, limited to the last `n` entries
(default 10, n 1..100). Prints `<index> <severity>` per entry, then
`DELTA <last-first>` (0 when fewer than 1 entry) and `DIR <up|down|flat>` (comparing last
to first). Errors: `ERR ARGS`, `ERR ID`, `ERR RANGE`.

### UNDO
Reverts the most recent successful mutating command (ADD, LOG, UPDATE, RESOLVE, DEL),
restoring full prior state including logs and counters. Prints `OK UNDO <command>` or
`ERR EMPTY` when the history stack is empty. Consecutive UNDOs walk back further.
Non-mutating commands (LIST/RANK/STATS/TREND) are not recorded.

## Determinism
No clocks, no RNG, no file I/O beyond stdin. Integer arithmetic only: means use floor
division of non-negative sums. Tie-breaks always terminate with ascending id.
