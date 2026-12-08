# ThreatBlocker — Model-B contract

Threat intelligence signal triage over a deterministic stdin/stdout line protocol.
Every numeric quantity is a non-negative integer; no floating point is used.

## Entities

A signal record has `id`, `channel` (`NET|PROC|FILE`), `severity` (0..100),
`confidence` (0..10000 basis points), `status`, `bytes` (0..1000000000).

Risk score: `score = (severity * confidence) // 10000`, hence 0..100.
Auto-containment: a freshly registered or updated record whose score reaches
`85` is moved to `BLOCKED`; the reply carries `auto=1`, otherwise `auto=0`.

## Commands

* `REGISTER id=<t> channel=<NET|PROC|FILE> severity=<0..100> confidence=<0..10000> [bytes=<0..1e9>]`
  -> `OK REGISTER id=.. score=.. status=.. auto=..` (`ERR DUPLICATE` on reuse)
* `UPDATE id=<t> [severity=..] [confidence=..] [bytes=..]` (at least one field)
  -> `OK UPDATE id=.. score=.. status=.. auto=..`
* `CONTAIN id=<t> mode=<BLOCK|QUARANTINE|CLEAR>`
  -> `OK CONTAIN id=.. status=.. score=..`
  Policy: `BLOCK` needs score >= 40, `QUARANTINE` needs score >= 20, `CLEAR` is
  always legal; `ERR POLICY_DENIED` otherwise, `ERR STATE_CONFLICT` if the target
  status already holds.
* `FILTER [channel=..] [status=..] [min_score=..] [max_score=..] [sort=score|id|bytes] [limit=..]`
  -> `OK FILTER count=<n>` then `ROW id=.. channel=.. score=.. status=.. bytes=..` lines.
  Defaults: min 0, max 100, sort `score` descending, `limit=0` means unlimited.
  Ties resolve by `id` ascending for every sort mode.
* `INSPECT id=<t>` -> `OK INSPECT id=.. channel=.. severity=.. confidence=.. score=.. status=.. bytes=..`
* `ROLLBACK steps=<n>` -> `OK ROLLBACK steps=<applied> entities=<n>`; restoring the
  state recorded before each of the last `n` mutations. History is capped at 64
  snapshots; `steps > available` yields `ERR INSUFFICIENT_HISTORY`.
* `REPORT [channel=..]` -> `OK REPORT scope=<ALL|channel> count=.. mean=.. median=.. p90=.. outliers=.. bytes=..`
  `mean = total // count`, `median` averages the two middles with integer floor,
  `p90` is `sorted[(count - 1) * 9 // 10]`, an outlier is `score > mean + 25`.
* `EXIT` / `QUIT` / EOF terminate with status 0. Blank lines are ignored.

## Errors

Every rejection prints exactly one `ERR CODE` line and processing continues:
`SYNTAX`, `UNKNOWN_COMMAND`, `UNKNOWN_FIELD`, `MISSING_FIELD`, `BAD_ARG`,
`DUPLICATE`, `NOT_FOUND`, `STATE_CONFLICT`, `POLICY_DENIED`,
`INSUFFICIENT_HISTORY`. Exit code stays 0 for all input.
