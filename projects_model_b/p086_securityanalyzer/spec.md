# SecurityAnalyzer — line protocol contract

Pure stdin -> stdout engine. Every input line is one command; blank lines are
skipped. `EOF`, `EXIT` and `QUIT` terminate with exit code 0. Every malformed
or rejected command prints exactly one line `ERR <CODE>` and never aborts the
session. All arithmetic is integer (scaled 0..100); there are no floats.

## Codes

SYNTAX  unknown verb, bad `key=value` shape, duplicate/empty key, unknown key
ARG     missing required key, non-integer token, bad severity label
RANGE   integer outside its documented inclusive range
NOT_FOUND asset or finding does not exist
DUPLICATE finding `(asset,cve)` already registered
STATE   patch requested on an already closed finding
EMPTY   rollback requested with an empty journal
FULL    asset capacity (512) or finding capacity (2048) reached

## Commands

REGISTER id=<asset> host=<host> [crit=<0..100>]
  crit defaults to 50. Asset ids/hosts are 1..64 chars of `[A-Za-z0-9_.:-]`.
  Duplicate id -> DUPLICATE. Prints `OK asset=<id> crit=<c>`.

FINDING asset=<id> cve=<cve> sev=<LOW|MED|HIGH|CRIT> cvss=<0..100>
  cve is 1..32 chars of `[A-Za-z0-9_.:-]`. Duplicate (asset,cve) -> DUPLICATE.
  Finding risk = cvss * weight / 100 (floor), weight LOW=20 MED=45 HIGH=75
  CRIT=100. Prints `OK finding=<cve> risk=<r>`.

PATCH asset=<id> cve=<cve>
  Open finding -> closed. Prints `OK closed=<cve>`. Already closed -> STATE.

FILTER [sev=<sev>] [asset=<id>] [status=<open|closed>] [cvss_min=<0..100>]
  Sorted by cvss desc, severity weight desc, cve asc, asset asc.
  Prints one `FINDING asset=.. cve=.. sev=.. cvss=.. status=.. risk=..` per row,
  then `FILTER count=<n> open=<o> risk=<sum>`; with no rows prints `NONE`.

REPORT [asset=<id>]
  No argument: one `ASSET id=.. host=.. crit=.. open=.. closed=.. risk=.. posture=.. top=..`
  per asset sorted by id, then `SUMMARY assets=<n> findings=<n> open=<n> total_risk=<r>`
  where posture = max(0,100-risk) and top is the worst open severity or NONE.
  With asset=<id>: that ASSET line plus `FINDING cve=.. sev=.. cvss=.. status=.. risk=..`
  rows sorted by cve, then `SUMMARY findings=<n> open=<n> risk=<r>`.

LEADERBOARD [n=<1..100>]
  n defaults to 5. Rows sorted by risk desc, open desc, id asc:
  `RANK pos=<i> id=.. host=.. risk=.. open=.. posture=..`
  then `METRICS mean=.. median=.. p90=.. spread=.. outliers=..`
  over all asset risk values (median = lower median; p90 = sorted[(9*n)//10],
  clamped to last; outliers = count of values strictly above 2*mean).

ROLLBACK [n=<1..1000>]
  n defaults to 1. Undoes the last n journaled mutations in reverse order:
  register -> asset removed, finding -> finding removed, patch -> reopened.
  n beyond journal length -> RANGE. Prints `ROLLBACK undone=<k> remaining=<j>`.
