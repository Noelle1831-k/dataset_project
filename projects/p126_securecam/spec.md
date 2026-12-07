# SecureCam CLI Specification

Headless stdin -> stdout line protocol engine. EOF or `QUIT` terminates with exit code 0.
Blank lines are ignored. Every accepted command prints one or more result lines.
Every rejected command prints exactly `ERR <CODE>` and the engine keeps running.

## Domain state

A camera record:

- `id`         : non-empty token, `[A-Za-z0-9_:-]+`
- `zone`       : non-empty token, `[A-Za-z0-9_:-]+`
- `tier`       : integer in `1..5` (1 = critical, 5 = low)
- `bitrate`    : integer kilobits/sec, `0..100000`
- `retention`  : integer days, `0..365`
- `active`     : `1` (online) or `0` (offline)
- `alerts`     : count of open alert records derived from EVENT history

A footage record is created implicitly by `EVENT` commands. Storage accounting uses
`bitrate * 86400 * retention / 8` bytes per camera (integer arithmetic, floor on
non-negative values only), expressed in whole megabytes afterwards.

## Commands

### CAM_ADD id zone tier bitrate retention active
Creates a camera. Fails `ERR DUP_ID` when the id already exists.
`ERR ARG_COUNT` on wrong arity, `ERR BAD_INT` on non-integer, `ERR RANGE` when out of range,
`ERR BAD_ID` when the id/zone token is malformed. Prints `OK ADD <id>`.

### CAM_UPDATE id tier bitrate retention active
Update the mutable fields of an existing camera. Prints `OK UPDATE <id>`.
`ERR NO_ID` when the camera is absent. All numeric validation rules apply again.

### CAM_DEL id
Removes a camera and all of its alert entries. Prints `OK DEL <id>`.
`ERR NO_ID` when absent.

### EVENT id kind severity
Records a security event for a camera: `kind` in `MOTION|TAMPER|BREACH|AUTH|OFFLINE`,
`severity` in `1..10`. Severity >= 7 marks the camera as `ALERT`, otherwise as `WARN`.
Prints `OK EVENT <id> <state>` where state is `ALERT` or `WARN`.
`ERR BAD_KIND` on unknown kind, `ERR RANGE` on out-of-range severity.

### QUERY [zone|tier|state]
- `QUERY ZONE <zone>`     : cameras in that zone, ordered by id ascending.
- `QUERY TIER <n>`       : cameras whose tier == n, ordered by id ascending.
- `QUERY STATE ALERT`    : cameras currently flagged ALERT, ordered by id ascending.
- `QUERY STATE WARN`     : cameras currently flagged WARN.
- `QUERY ID <id>`        : one camera record line.

Each camera line is:
`CAM <id> <zone> <tier> <bitrate> <retention> <active> <state> <alerts>`
State is `ALERT` / `WARN` / `OK`. Empty result prints `NONE`.

### RANK n [zone]
Deterministic ranking over all cameras. Primary key: effective risk score descending.
Effective risk score is
`score = severity_sum * 100 + (6 - tier) * 40 + alerts * 25 + (active == 0 ? 60 : 0)`
where `severity_sum` is the sum of recorded event severities (0 when none).
Tie-break: higher severity_sum, then lower tier, then id ascending (lexicographic byte order).
Prints at most `n` lines: `RANK <pos> <id> <score>`; empty prints `NONE`.

### STATS
Global aggregate report, fixed order:
```
STATS cams=<n> online=<n> alerts=<n> warns=<n> events=<n> severity=<sum> bytes=<n> mb=<n> mean=<n> median=<n>
```
`mb` is floor(bytes / 1000000). `mean` is the floor integer mean severity over recorded
events (0 when no events). `median` is the lower median of severities ordered ascending,
computed with an insertion sort over a scratch copy.

### UNDO n
Roll back the last `n` mutating commands (`CAM_ADD`, `CAM_UPDATE`, `CAM_DEL`, `EVENT`).
`UNDO` with no argument rolls back 1 step. Prints `OK UNDO <applied>` where applied is the
number of steps actually reverted (may be less than requested when history is short).
`ERR RANGE` when n < 0. `ERR BAD_INT` on non-integer. UNDO itself is not recorded.
History holds at most 64 snapshots; older entries are evicted (ring, oldest first).

## Error codes

`ERR ARG_COUNT`, `ERR BAD_INT`, `ERR RANGE`, `ERR BAD_ID`, `ERR BAD_KIND`,
`ERR NO_ID`, `ERR DUP_ID`, `ERR UNKNOWN_CMD`, `ERR BAD_SUB`.

## Determinism rules

- Only integer arithmetic; no floating point output.
- All sorting is stable and total because the final tie-break is the unique camera id.
- No clock, no RNG, no file I/O.
