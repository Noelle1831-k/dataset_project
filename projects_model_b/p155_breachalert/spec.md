# BreachAlert CLI Specification

All input is line-oriented stdin. Blank lines are ignored. `EXIT`, `QUIT`, or EOF stops with status 0. Successful commands print `OK`, query commands print a header and canonical rows, and every invalid request prints one `ERR <CODE>` line without stopping the engine.

## Domain

A finding has `id` (1-12 alphanumeric), `asset` (1-16 alphanumeric), `category` (AUTH, NETWORK, DATA, MALWARE, PRIVILEGE), `severity` (1-5), `confidence` (0-10000 basis points), `status` (OPEN, TRIAGED, RESOLVED, SUPPRESSED), `score`, and `alert` (0/1). Score is exactly `severity * 1000 + confidence / 20` using non-negative integer floor division. An alert is active when `severity >= 4 && confidence >= 8000`.

## Commands

- `REGISTER id asset category severity confidence` creates OPEN finding. Duplicate IDs are rejected. Output: `OK REGISTER id=<id> score=<n> status=OPEN alert=<0|1>`.
- `UPDATE id field=value ...` updates any of asset, category, severity, confidence, status. Missing IDs fail. Status moves: OPEN->TRIAGED, OPEN->SUPPRESSED, TRIAGED->RESOLVED, TRIAGED->SUPPRESSED, or unchanged. Output: `OK UPDATE id=<id> score=<n> status=<status> alert=<0|1>`.
- `REMOVE id` removes a RESOLVED or SUPPRESSED finding only. Output: `OK REMOVE id=<id>`.
- `ROLLBACK steps` restores the registry snapshot before the last N successful mutations and drops those journal entries. `steps` is 0..journal length. Output: `OK ROLLBACK steps=<n> total=<remaining>`.
- `FILTER key=value ...` supports up to four AND predicates over id/asset/category/status/alert exactly and severity/confidence/score with `=`, `>=`, `<=`, `>`, `<`. Rows sort by id. Output header `RESULT count=<n>` then `ROW id=<id> asset=<asset> category=<category> severity=<n> confidence=<n> score=<n> status=<status> alert=<0|1>`.
- `LEADERBOARD [top]` defaults to 5 and accepts 1..100. Ordering is score descending, severity descending, then id ascending. Output `BOARD count=<n>` then `RANK pos=<i> id=<id> score=<score> severity=<severity>`.
- `REPORT` emits exactly two lines: `REPORT total=<n> open=<n> triaged=<n> resolved=<n> suppressed=<n> alerts=<n>` and `SCORE mean=<n> median=<n> p90=<n> min=<n> max=<n>`. Statistics are integer floors; empty score sets report zeros. p90 uses nearest-rank ceiling at index `ceil(0.9*n)-1`.

## Error Codes

`SYNTAX`, `ARG`, `ID`, `ASSET`, `CATEGORY`, `SEVERITY`, `CONFIDENCE`, `STATUS`, `FIELD`, `DUP`, `NOTFOUND`, `STATE`, `TRANSITION`, `RANGE`, `COMMAND`. Mutations are validated completely before a journal snapshot is recorded.
