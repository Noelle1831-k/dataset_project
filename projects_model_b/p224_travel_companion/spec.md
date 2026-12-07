# Travel Companion — Line Protocol Spec (Model-B)

Deterministic stdin -> stdout engine. Blank lines ignored. Unknown or malformed
input prints `ERR <CODE>` and continues with exit code 0. `EOF`, `EXIT`, `QUIT`
terminate with exit code 0.

## Domain
A *trip* is registered with an integer id, a traveller name, a route code, an
integer distance in kilometres, an integer duration in minutes, and an integer
budget in cents. Scores are integers in basis points (0..10000).

Score formula (all integer, non-negative floor division):

```
speed_bps  = duration == 0 ? 10000 : (distance * 600000) / duration
             (capped at 10000)
value_bps  = budget == 0 ? 0 : (distance * 100000) / budget
             (capped at 10000)
score      = (speed_bps * 3 + value_bps * 2) / 5
```

`score` is therefore always an integer in `[0, 10000]`.

## Commands
- `REGISTER id=<n> name=<word> route=<code> dist=<n> mins=<n> budget=<cents>`
  Adds a trip. Duplicate id -> `ERR DUP_ID`. `dist` must be `>= 1`, `mins`
  `>= 0`, `budget >= 0`.
- `UPDATE id=<n> [dist=<n>] [mins=<n>] [budget=<cents>] [route=<code>] [status=<ACTIVE|PAUSED|CLOSED>]`
  Mutates an existing trip and recomputes its score. At least one field is
  required. Missing id -> `ERR NOT_FOUND`. Rejects updates on `CLOSED` trips
  with `ERR CLOSED`. A `PAUSED` trip may move to `ACTIVE` or `CLOSED`.
- `REMOVE id=<n>` Deletes an existing trip; a `CLOSED` trip may not be removed
  (`ERR CLOSED`). Missing id -> `ERR NOT_FOUND`.
- `ROLLBACK [steps=<n>]` Replays the journal backwards `n` steps (default 1,
  `n >= 0`) restoring triples. Emits `ROLLBACK ok=<applied> depth=<remaining>`.
- `FILTER [route=<code>] [min=<bps>] [max=<bps>] [status=<S>] [order=<asc|desc>]`
  Prints `FILTER count=<n>` then one `TRIP` line per match in canonical id
  order (asc/desc). Empty result still prints the zero count line.
- `LEADERBOARD [k=<n>] [route=<code>] [status=<S>]` Top-K by score, tie-break
  `score desc, dist desc, id asc`. Prints `LEADERBOARD count=<n>` then
  `RANK rank=<i> id=<id> name=<name> score=<bps>`.
- `REPORT` Aggregate stats: `REPORT count=<n> dist_total=<n> mins_total=<n>
  budget_total=<n> burned=<cents> score_mean=<bps> score_median=<bps>
  score_p90=<bps> score_min=<bps> score_max=<bps>`. Empty registry reports all
  zeros.
- `INSPECT id=<n>` Full record plus its current journal depth.
- `EXIT` / `QUIT` / `EOF` stop with exit 0.

## Editor note
All arithmetic is integer; no floating point is used anywhere. Tie-breaking is
fully specified so every language produces identical bytes.
