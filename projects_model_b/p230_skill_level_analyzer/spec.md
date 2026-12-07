# Skill Level Analyzer — Model B Specification

The engine reads stdin lines and writes stdout lines. Blank lines are ignored.
Commands are case-insensitive; argument keys are lowercase. Tokens are separated
by whitespace and every argument has the form `key=value`. Unknown, duplicate,
missing, or out-of-range arguments produce one `ERR ARG` line. Malformed tokens
produce `ERR SYNTAX`; unknown verbs produce `ERR UNKNOWN`. Every error keeps the
process alive and the final exit code is 0. `EXIT` and `QUIT` stop with code 0.

## Skill record and rating

Fields: `skill` (lowercase slug, 1..24 chars, first char a-z, remaining a-z/0-9/_/-),
`attr` (0..100), `complexity` (1..10), `progression` (0..100). The exact integer
difficulty rating is:

```
score = 100 + 3*attr + 40*complexity + 2*(100-progression)
```

Bands: `READY` when score <= 350, `TRAINING` when score <= 650, otherwise `BLOCKED`.

## Commands

- `REGISTER skill=<id> attr=<n> complexity=<n> progression=<n>` adds a skill.
  A duplicate id yields `ERR EXISTS`. Reply:
  `OK REGISTER <id> score=<n> status=<BAND>`.
- `UPDATE skill=<id> [attr=<n>] [complexity=<n>] [progression=<n>]` changes one
  or more supplied fields together. No fields yields `ERR ARG`; missing id yields
  `ERR NOTFOUND`. Reply: `OK UPDATE <id> score=<n> status=<BAND>`.
- `REMOVE skill=<id>` deletes a skill. Reply:
  `OK REMOVE <id> remaining=<count>`; missing id yields `ERR NOTFOUND`.
- `ROLLBACK steps=<n>` restores the snapshot before the last `n` successful
  mutating operations (REGISTER/UPDATE/REMOVE), discarding those journal entries.
  `steps` is 1..100; not enough history yields `ERR NOHISTORY` without changes.
  Reply: `OK ROLLBACK steps=<n> skills=<count>`.
- `QUERY [mode=<all|ready|training|blocked>] [min_attr=<n>] [max_complexity=<n>]
  [min_progression=<n>] [sort=<id|score|attr|complexity|progression>]
  [order=<asc|desc>] [limit=<1..100>]` filters records inclusively, sorts by the
  requested field in the requested direction, then by id ascending as a stable
  tie-breaker. Defaults: mode=all, sort=score, order=desc, limit=100. Reply is
  `RESULT count=<n>` followed by `SKILL <id> score=<n> status=<BAND> attr=<n>
  complexity=<n> progression=<n>` rows.
- `LEADERBOARD top=<1..100>` ranks by score descending, then id ascending, and
  emits `RANK <pos> <id> score=<n> status=<BAND>` rows.
- `REPORT` takes no arguments and emits:
  `SUMMARY skills=<n> ready=<n> training=<n> blocked=<n>` and
  `STATS mean=<n> median=<n> p90=<n> max=<n> min=<n> outliers=<n>`.
  Mean uses floor division. Median is the lower median for even counts. p90 uses
  rank `ceil(0.90*n)` (one-based). Empty statistics are all zero. An outlier has
  absolute deviation from the integer mean strictly greater than 200.

`EXIT`/`QUIT` require no arguments. End of input exits 0.
