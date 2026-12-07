# Dice Roll Simulator — Model-B CLI Specification

Deterministic stdin -> stdout engine. Blank lines are ignored. `EOF`, `EXIT`, and `QUIT`
terminate with exit code 0. Invalid input prints one `ERR <CODE>` line and never crashes.

## Configuration

`INIT [sides=..] [count=..] [seed=..] [threshold=..]`

| key | range | default |
| --- | --- | --- |
| sides | 2..100 | 6 |
| count | 1..10 | 2 |
| seed | 0..2147483646 | 1 |
| threshold | 0..2000 | 0 |

INIT always resets the RNG, roll table and undo journal, then prints
`OK INIT SIDES=<s> COUNT=<c> SEED=<seed> THRESH=<t>`.

RNG is MINSTD: `state = (state * 48271) % 2147483647`, seed 0 becomes 1,
and each die is `(state % sides) + 1`.

## Commands

- `ROLL [n=1..50]` rolls the configured set `n` times. Each record prints
  `ROLL ID=<id> D=<v1,v2,...> SUM=<s> SCORE=<sc>`. When `threshold > 0` and
  `sum >= threshold`, an additional `ALERT ID=<id> SUM=<s>` line follows; three
  consecutive hits add `ALERT STREAK=3`.
- `EVAL [id=..]` inspects the newest roll (or a given id) and prints
  `EVAL ID=.. SUM=.. MIN=.. MAX=.. DISTINCT=.. STRAIGHT=0|1 UNIFORM=0|1 SCORE=..`.
- `UNDO [n=1..50]` removes the newest `n` rolls, prints `UNDO N=<n> LEFT=<left>`;
  it is atomic and answers `ERR EMPTY` when fewer than `n` rolls exist.
- `STATS` prints `STATS N=.. MEAN=.. MEDIAN=.. MIN=.. MAX=.. P25=.. P75=.. SD=..`
  using integer floor arithmetic and integer square root.
- `REPORT [k=1..10] [min=0..10000]` prints `RANK <r> ID=<id> SCORE=<sc> SUM=<s>`
  for rolls whose sum is at least `min`, sorted by score descending, sum descending,
  then id ascending.
- `EXIT` / `QUIT` prints `BYE` and stops.

## Errors

`ERR SYNTAX` malformed token or non-numeric value; `ERR ARG` unknown/duplicate key;
`ERR RANGE` value outside its bounds; `ERR STATE` command before `INIT`;
`ERR NOT_FOUND` unknown roll id; `ERR EMPTY` no rolls available.

## Scoring (exact integers)

`score = sum * 100`, plus 500 for all-equal dice, plus 300 for a strict
consecutive straight of at least three dice, plus 200 when some face appears
three or more times.
