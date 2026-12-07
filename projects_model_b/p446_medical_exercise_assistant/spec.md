# Medical Exercise Assistant (Model-B)

Deterministic stdin/stdout rehabilitation coach. Every input line is either blank or
`COMMAND key=value ...`. EOF, `EXIT` and `QUIT` stop with exit code 0. Errors print one
`ERR <CODE>` line and never abort the session.

## Commands
- `DEFINE ex=<id> condition=<id> level=<1..5> reps=<1..50> hold=<0..60> impact=<0..100> [name=<id>]`
  Add a catalog exercise. Duplicate ids are rejected.
- `ENROLL patient=<id> ex=<id> days=<1..90> goal=<1..50>`
  One active plan per patient; the exercise must exist. Enrollment is the daily rep goal.
- `LOG patient=<id> ex=<id> reps=<0..200> pain=<0..10> adherence=<0..100>`
  Record one completed session for the patient's current plan.
- `FILTER condition=<id> [max_level=<1..5>] [max_impact=<0..100>] [sort=<id|level|impact>] [limit=<1..100>]`
  Print matching exercises as `EX ...`, then `COUNT n`. Sorts always tie-break on id.
- `REPORT scope=patient patient=<id>` or `REPORT scope=leaderboard [k=<1..20>] [condition=<id>]`
  Patient reports use integer completion basis points, adherence, pain, median,
  nearest-rank p90, outlier count and a weighted 0..100 score. Leaderboards rank
  score descending, adherence descending, then patient id ascending.
- `ROLLBACK steps=<1..50>` Restore the state preceding that many successful mutations.
- `EXIT` / `QUIT` Stop.

## Canonical output
- `OK DEFINED ex=<id>`
- `OK ENROLLED patient=<id> ex=<id>`
- `OK LOGGED patient=<id> sessions=<n>`
- `OK ROLLBACK steps=<n>`
- `REPORT patient=<id> sessions=<n> completion=<0..100> adherence=<0..100> pain_tenths=<n> median_reps=<n> p90_reps=<n> outliers=<n> score=<0..100> alerts=<n>`
- `RANK pos=<n> patient=<id> score=<n> sessions=<n> adherence=<n>`

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR DUPLICATE`,
`ERR STATE`, `ERR EMPTY`, `ERR UNKNOWN`. All arithmetic is non-negative integer
floor division, so all four language ports agree exactly.
