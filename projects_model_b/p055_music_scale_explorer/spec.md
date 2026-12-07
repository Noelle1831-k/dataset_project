# Music Scale Explorer (Model-B)

Deterministic stdin/stdout symbolic scale catalog. Every command is one line of
space-separated `key=value` fields. Blank lines are ignored. Output is canonical
and uses integer arithmetic only. Invalid input prints `ERR <CODE>` and keeps
the session alive; `EXIT` or EOF ends with status 0.

## Commands

- `DEFINE id=<id> name=<name> root=<0..11> pattern=<steps> [rating=<0..1000>]`
  creates a scale. `pattern` is 3..12 comma-separated positive semitone steps;
  total span is limited to 48. Default rating is 500.
- `UPDATE id=<id> [name=...] [root=...] [pattern=...] [rating=...]` mutates at
  least one allowed field.
- `REMOVE id=<id>` deletes a scale.
- `INSPECT id=<id>` reports pitches, degrees, span, and unique pitch classes.
- `FILTER [root=..] [min_deg=..] [max_deg=..] [min_rating=..] [max_rating=..]`
  `[sort=id|name|rating|span|degrees|unique] [desc=0|1] [limit=0..64]`
  returns matching rows. `limit=0` means no limit. Ties break by id ascending.
- `REPORT` returns count, total rating, average basis points, upper median,
  p90 (nearest rank on a zero-based index), top id, and unique-class bounds.
- `ROLLBACK [steps=<1..128>]` restores an earlier immutable snapshot.
- `EXIT` / `QUIT` stop immediately.

## Output forms

`OK DEFINE id=<id> rev=<n> count=<n>`
`OK UPDATE id=<id> rev=<n>`
`OK REMOVE id=<id> rev=<n> count=<n>`
`OK SCALE id=<id> name=<name> root=<n> rating=<n> degrees=<n> span=<n> unique=<n> pattern=<a,b,...> pitches=<p,...>`
`OK FILTER matched=<n> returned=<n>` followed by `ITEM id=... name=... root=... rating=... degrees=... span=...`
`OK REPORT count=<n> total_rating=<n> avg_bp=<n> median=<n> p90=<n> top=<id|-> unique_min=<n> unique_max=<n>`
`OK ROLLBACK steps=<n> rev=<n> count=<n> history=<n>`

## Error codes

`CMD`, `ARG`, `RANGE`, `EXISTS`, `NOT_FOUND`, `FULL`, `EMPTY`. All are prefixed
with `ERR `. Mutations are journaled after successfully changing state. A
rollback restores the whole registry snapshot, truncating later history.
