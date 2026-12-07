# p418_medical_symptom_analyzer — line protocol

stdin -> stdout, one command per line. Blank lines ignored. `EXIT` / `QUIT` / EOF
terminate with exit code 0. All failures print `ERR <CODE>` and keep the
process alive. Integers only; no floating point anywhere.

## Records

A condition is `id` (1..24 chars, `[A-Za-z0-9_]`), `name` (2..24 chars,
`[A-Za-z][A-Za-z0-9_-]*`), `acuity` (0..100), `weight` (1..1000) and
1..8 unique lowercase symptom tokens (`[a-z][a-z0-9_]{1,11}`).
`risk = acuity * weight // 10` (0..10000).
Bands: `CRITICAL` >= 7000, `HIGH` >= 4500, `MODERATE` >= 2000, else `LOW`.

## Commands

- `REGISTER <id> <name> <acuity> <weight> <sym1,sym2,...>`
  -> `REGISTERED id=.. name=.. acuity=.. weight=.. syms=.. risk=.. band=..`
  plus `ALERT id=.. acuity=.. risk=..` when acuity >= 85.
- `UPDATE <id> <field>=<value> [...]` fields: `acuity`, `weight`, `symptoms`.
  -> `UPDATED id=.. acuity=.. weight=.. syms=.. risk=.. band=..`
  plus `ALERT ...` when acuity rises to >= 85 from below.
- `REMOVE <id>` -> `REMOVED id=.. count=<remaining>`
- `ANALYZE <sym1,sym2,...>` -> up to 5 best matches:
  `DIAG <id> <name> score=.. matched=.. acuity=.. weight=..`
  where `coverage = matched*10000 // |condition symptoms|`,
  `relevance = matched*10000 // |query|`, `score = (coverage*3 + relevance*2) // 5`;
  then `SUMMARY candidates=.. best=<id|NONE> mean_score=..`
  Ranking: score desc, acuity desc, weight desc, id asc.
- `FILTER <lo> <hi> <symptom|*> <order>` inclusive acuity range,
  order in `acuity_desc|acuity_asc|weight_desc|id_asc`.
  -> `FILTER count=.. lo=.. hi=.. sym=.. order=..` then
  `ROW <id> <name> acuity=.. weight=.. syms=.. risk=..`
- `ROLLBACK <n>` -> `ROLLBACK applied=.. count=.. seq=..` (snapshot replay,
  journal keeps at most 64 pre-mutation frames).
- `REPORT` -> `REPORT count=.. mean_acuity=.. median_acuity=.. p90_acuity=..
  outliers=.. symptoms=.. high_risk=..` (lower median, floor mean,
  90th percentile index `min(n-1, n*9//10)`, outlier when
  `acuity*2 < mean` or `acuity*2 > mean*3`).

## Error codes

`SYNTAX` malformed arity/token, `VALUE` non-integer or out-of-range number,
`DUPLICATE` existing id, `NOT_FOUND` unknown id, `BAD_FIELD` bad update key,
`BAD_RANGE` lo > hi, `BAD_ARG` unknown sort order, `LIMIT` registry full
(256 records), `EMPTY` rollback with no frames, `UNKNOWN_CMD` unknown verb.
