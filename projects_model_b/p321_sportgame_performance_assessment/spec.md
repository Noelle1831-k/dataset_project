# SportGame Performance Assessment (Model-B CLI)

Pure stdin to stdout. One command per non-blank line. Unknown syntax prints `ERR SYNTAX`
and the process continues with exit code 0. `EXIT` stops the session.

## Commands

- `REGISTER athlete=<id> sport=<sport> position=<pos>`: add one athlete. Sport is one of
  soccer, basketball, hockey, tennis, rugby. IDs and positions are 1..16 chars of
  ASCII letters, digits, `_` or `-`.
- `LOG athlete=<id> match=<match> goals=<n> assists=<n> minutes=<n> rating=<n>`: append a
  match record. Record IDs are `R1`, `R2`, ... and are reused after rollback. Limits:
  goals 0..20, assists 0..20, minutes 0..120, rating 0..100. A match is unique per athlete.
- `UPDATE rec=<Rn> field=<goals|assists|minutes|rating> value=<n>`: change one metric with
  the same bounds as LOG.
- `REMOVE rec=<Rn>`: delete a record.
- `ROLLBACK steps=<n>`: restore the state before the last n successful mutations. History
  is discarded after the restoration and successful record IDs may be reused.
- `FILTER sport=<sport|ANY> min_goals=<n> sort=<goals|assists|minutes|rating|rec> limit=<n>`:
  return matching records, sorted descending with record number ascending as tie breaker.
- `LEADERBOARD sport=<sport> metric=<goals|assists|minutes|rating|score> top=<n>`: aggregate
  athletes with at least one game. Score is the sum of goals*100 + assists*60 + minutes +
  rating*10. Ties sort by athlete ID ascending.
- `REPORT athlete=<id>`: per-athlete rollup of games, totals, integer mean/median/p90/best
  for rating and impact scores, plus the count of impact scores above twice the mean.

## Deterministic formatting

Success starts with `OK <COMMAND> ...`. Filter rows start with `ROW`, leaderboard rows with
`RANK`, report metrics with `METRIC` and report flags with `FLAG`. All arithmetic is integer;
averages and medians use non-negative floor division. Errors are `ERR <CODE>`: SYNTAX, ARG,
CMD, BOUNDS, RANGE, EMPTY, DUP_ID, DUP_MATCH, NOT_FOUND.
