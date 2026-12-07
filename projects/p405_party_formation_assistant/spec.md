# Party Formation Assistant

A deterministic, turn-based RPG party planning engine operating on a line protocol
over standard input and standard output.

## Commands

- `INIT` - clear roster, party and undo history.
- `ADD <id> <name> <class> <power> <synergy>` - add a character. `id` is 1..9999,
  name is 1..16 alphanumeric/underscore/dash characters, class is one of
  `tank healer dps mage rogue support`, power and synergy are 0..999.
- `DEL <id>` - remove a character from the roster and from the current party.
- `SET <id> <power> <synergy>` - update combat statistics of a character.
- `FORM <maxsize>` - build an optimal party of at most `maxsize` (1..8) members.
- `EVAL` - report score, base power, pair synergy, class bonus and party size.
- `QUERY CLASS <class>` - list matching characters by power descending, id ascending.
- `QUERY PARTY` - list current party member ids in ascending order.
- `TOP <k>` - list the top `k` characters by power descending, synergy descending,
  id ascending.
- `STATS` - roster count, total power, integer mean power, min power, max power and
  distinct class count.
- `UNDO` - restore the state before the most recent successful mutation.
- `QUIT` or EOF - exit with status 0.

## Scoring

For a non-empty party:

`score = sum(power) + pair + 25 * distinctClasses + roleBonus`

`pair` sums over every unordered pair: `(synergy_a + synergy_b) // 2` when the
classes differ, otherwise `(synergy_a + synergy_b) // 4`. All arithmetic is on
non-negative integers.

`roleBonus` is 100 for a tank, 100 for a healer and an extra 60 when both roles
are present. An empty party scores 0.

## Formation search

`FORM` greedily inserts the candidate maximizing `(score, power, -id)` until the
party is full, then performs up to four deterministic swap-improvement passes.
Each pass scans selected ids ascending and replaces a slot only on a strict score
increase. Output ids are sorted ascending.

## Errors

Invalid input prints a single `ERR <CODE>` line and leaves state unchanged. Codes
are `ARGS`, `DUP`, `NOENT`, `CLASS`, `RANGE`, `UNKNOWN`. Errors never change the
process exit code, which stays 0.
