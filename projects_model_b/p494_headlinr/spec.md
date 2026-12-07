# Headlinr Model-B CLI

## Protocol
One command per stdin line; blank lines are ignored. Tokens are whitespace-separated
`key=value` fields. Every successful command prints canonical `OK ...` or block output.
Errors print exactly `ERR CODE` and processing continues. `EXIT` or `QUIT` exits 0.

## Commands
- `PUBLISH id=<slug> topic=<slug> source=<slug> quality=<0..100> length=<1..100000>`
  adds an article and assigns a monotonic publication sequence.
- `REVISE id=<slug> [quality=..] [length=..] [topic=..] [source=..]` updates at least one field.
- `RETRACT id=<slug>` removes an article.
- `PREF topic=<slug> weight=<0..100>` sets a topic preference.
- `HEADLINES [topic=<slug|*>] [source=<slug|*>] [limit=<1..100>]` returns ranked rows;
  defaults are `topic=*`, `source=*`, `limit=10`.
- `ROLLBACK [steps=<1..1000>]` restores prior successful states, default one step.
- `REPORT` prints integer rollups over currently active articles.

## Ranking
For article `a`, with `p` its preferred topic weight (0 when absent):
`score = p*1000000 + quality*10000 + (1000 - min(length,1000))`.
Rows sort by score descending, quality descending, length ascending, id ascending.
`mean` is floor division; `median` of an even sample floors the two central values;
`p90` uses nearest-rank ceiling. All arithmetic is non-negative integer arithmetic.

## Error codes
`SYNTAX`, `ARGS`, `VALUE`, `EXISTS`, `NOT_FOUND`, `UNKNOWN`.
