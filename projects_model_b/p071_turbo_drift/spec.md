# Turbo Drift (Model B)

Pure stdin to stdout, one command per line. Blank lines are ignored; `EXIT`
and `QUIT` terminate with status 0. Every invalid input prints one
`ERR <CODE>` line and leaves the process alive.

## Commands

- `REGISTER car=<id> name=<label> power=<0..100> grip=<0..100> weight=<50..100>`
  Adds a unique car. Output: `OK REGISTER car=<id>`.
- `TUNE car=<id> power=<delta> grip=<delta>` where deltas are `-40..40`.
  Attributes clamp to `0..100`. Output: `OK TUNE car=<id> power=<p> grip=<g>`.
- `RUN car=<id> angle=<0..90> combo=<0..10> speed=<0..200>`
  Computes `score=(power*40+grip*35+speed*25+angle*60+combo*300+(100-weight)*10)/10`
  using non-negative integer floor division. Output:
  `OK RUN car=<id> score=<s> best=<b> runs=<n>`.
- `ROLLBACK steps=<1..1000>` restores the snapshot before that many mutations.
  Output: `OK ROLLBACK restored=<steps>`.
- `LEADERBOARD limit=<1..256> min_score=<0..1000000>` Optional `car=<id>`.
  Sorted by best descending, total descending, then id ascending.
  First line `LEADERBOARD count=<n>`, then
  `RANK rank=<i> car=<id> best=<b> total=<t> runs=<r>`.
- `REPORT` prints aggregate car/run/best/total/mean/median/p90/alert counts.
- `EXIT` stops. Unknown commands and malformed key/value lines print `ERR`.

## Error codes

`SYNTAX`, `UNKNOWN_COMMAND`, `BAD_ARG`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`.

## Determinism

No time, randomness, files or network. Car IDs are ASCII alphanumeric plus
`_` and `-`, length 1..16. All arithmetic is signed 64-bit integer based.
