# Science Discovery (Model B)

A stdin/stdout experiment registry. Each experiment has an id, field, tier 1..5,
score, sample count, run count, revision, and one of four states.

## Commands
- `REGISTER <id> <field> <tier>` creates an OPEN experiment.
- `RUN <id> <samples>` adds `samples * (field_weight + tier)` score points.
- `UPDATE <id> <tier>` changes tier while OPEN or ACTIVE.
- `REMOVE <id>` moves an experiment to REMOVED.
- `FILTER [field=f] [status=s] [min=n] [sort=score|id] [limit=k]` lists matches.
- `ROLLBACK <id>` restores the most recent pre-mutation snapshot.
- `REPORT` prints integer-only aggregate metrics.
- `EXIT` (or QUIT/EOF) stops with status 0.

Fields: physics(5), chemistry(4), biology(3), astronomy(6), geology(2).
States: OPEN, ACTIVE, VERIFIED, REMOVED. A run at score >= 2000 verifies.
Invalid lines return one `ERR <CODE>` line and processing continues.

## Canonical output
`EXP <id> <field> <tier> <STATUS> <score> <samples> <runs> <rev>`
Scores are non-negative integers; means use floor division. FILTER sorts by
score descending then id ascending. REPORT uses the lower median and nearest-rank p90.
