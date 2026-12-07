# Skill Level Analyzer

A line-oriented stdin/stdout engine for evaluating RPG skill difficulty. Every command is
whitespace separated, blank lines are ignored, and `QUIT` or EOF exits with status 0.
Numeric state is integer-only. Errors are printed as `ERR <CODE>` and never terminate the
session.

## Skill model
A skill has a positive integer id (1..2000000000), a single-token name (1..31 bytes), and
three training parameters in 1..100: `attr`, `complexity`, and `progression`.

Difficulty is exact integer arithmetic:

```
difficulty = (attr * 3 + complexity * 5 + progression * 2) // 10
```

Tiers use inclusive lower bounds: `NOVICE` (<20), `INTERMEDIATE` (<40), `ADVANCED` (<60),
`EXPERT` (<80), and `MASTER` (>=80).

## Commands
- `INIT` clears all skills and undo history, printing `OK INIT`.
- `ADD <id> <name> <attr> <complexity> <progression>` inserts a unique skill and prints
  `OK ADD <id> <difficulty> <tier>`.
- `UPDATE <id> <attr> <complexity> <progression>` mutates the three parameters and prints
  `OK UPDATE <id> <difficulty> <tier>`.
- `DEL <id>` removes a skill and prints `OK DEL <id>`.
- `EVAL <id>` prints `EVAL <id> <difficulty> <tier>`.
- `STATE <id>` prints `STATE <id> <name> <attr> <complexity> <progression> <difficulty> <tier>`.
- `QUERY <tier|ALL>` prints `QUERY <count>` followed by `ITEM <id> <name> <difficulty> <tier>`
  for matching skills in ascending id order.
- `RANK <k>` prints `RANK <count>`, then up to k skills ordered by descending difficulty and
  ascending id, each as `RANK <position> <id> <name> <difficulty> <tier>`.
- `STATS` prints `STATS <count> <avg> <min> <max> <median> <novice> <intermediate> <advanced>
  <expert> <master>`. Average and median use floor division. Empty values are zero.
- `UNDO` reverses the latest ADD, UPDATE, or DEL and prints `OK UNDO <kind> <id>`.
- `QUIT` exits silently.

Capacity is 1000 skills and history depth is 4096 actions. Invalid syntax, arguments,
ranges, duplicate, missing, empty-history, capacity, and unknown-command cases print
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR CAP`,
and `ERR CMD` respectively.
