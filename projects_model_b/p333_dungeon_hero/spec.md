# Dungeon Hero — Model-B CLI Contract

## Run protocol
One command per stdin line. Blank lines are ignored. Tokens are whitespace-separated
`key=value` pairs after the first command token. Commands and keys are case-insensitive;
hero identifiers preserve case. `EOF`, `EXIT`, and `QUIT` terminate with status 0.
Every malformed or rejected request prints exactly one `ERR <CODE>` line and keeps the
process alive. All state arithmetic is signed-64-bit-safe integer arithmetic.

## Entities
A hero has an id (1..12 letters, digits, `_`, `-`), class (`knight`, `rogue`, `mage`),
current/max hp, attack, defense, gold, floor, turns, kills, and a derived score.
Score = `hp*3 + atk*7 + def*4 + gold*2 + floor*15 + kills*20 + turns*5`.
Status is `fallen` at 0 hp, `wounded` at or below one third of max hp, else `active`.

## Commands
- `REGISTER hero=<id> class=<knight|rogue|mage> hp=<1..9999> atk=<0..999> def=<0..999> gold=<0..9999> floor=<1..99>`
  Creates one hero. Duplicate identifiers are rejected. Prints `OK REGISTER id=<id> score=<n>`.
- `ACT hero=<id> action=<attack|guard|search|rest> power=<0..99>`
  Applies a deterministic turn, journals the prior snapshot, and prints one OK line.
  Attack compares `atk + power` against threat `floor*8 + 20`.
- `ROLLBACK hero=<id> steps=<1..64>` restores the state before that many successful ACT turns.
  Insufficient history prints `ERR HISTORY`.
- `FILTER class=<c> status=<active|wounded|fallen> min_score=<n> max_hp=<n>`
  Every criterion is optional but at least one is required. Results are id-ascending.
- `LEADERBOARD top=<1..100> sort=<score|gold|hp>` ranks all heroes descending by the
  chosen field, then score descending, then id ascending.
- `REPORT hero=<id>` prints the hero record followed by integer statistics for all heroes.
- `EXIT` or `QUIT` prints `BYE` and stops.

## Aggregate metrics
For n registered heroes: mean is `sum // n`; median is the middle element or the
floor-average of the two middle elements; p90 is sorted index `(n-1)*9//10`; MAD is
`sum(abs(score-mean)) // n`; an outlier is any score strictly above `mean + 2*MAD`.
