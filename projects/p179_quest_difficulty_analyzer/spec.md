# Quest Difficulty Analyzer

A line-oriented, deterministic quest roster analyzer. Every command reads from standard input and writes one or more result lines to standard output. Blank lines are ignored; `QUIT` or end-of-file exits with status 0.

## Quest model and score

Each quest has a unique identifier and three integer parameters:

- `enemy` in `1..100` (enemy strength)
- `skill` in `1..100` (required skill)
- `time` in `1..1000` (time limit in minutes)

The integer difficulty score is:

```
score = enemy * 4 + skill * 3 + max(0, 300 - time)
```

Grades are assigned by exact score thresholds: `S` for 850 and above, `A` for 700 and above, `B` for 550 and above, `C` for 400 and above, otherwise `D`.

Identifiers contain 1 to 24 characters drawn from letters, digits, `_`, and `-`. They are case-sensitive.

## Commands

- `ADD <id> <enemy> <skill> <time>` creates a quest. Duplicate ids are rejected.
- `UPDATE <id> <enemy> <skill> <time>` replaces all three parameters of an existing quest.
- `DEL <id>` removes an existing quest.
- `UNDO` reverts the most recent successful `ADD`, `UPDATE`, or `DEL`. Each command line produces at most one history entry. History holds up to 256 entries; the oldest entry is discarded when full.
- `RATE <id>` prints the quest score and grade with its parameters.
- `TOP <k> [grade]` ranks quests by descending score, then ascending id. `k` is a positive integer. An optional grade (`S`, `A`, `B`, `C`, `D`, or `ALL`) filters the ranking.
- `STATS` reports count, score total, integer mean, minimum, maximum, and grade counts.

## Output forms

```
OK ADD <id> <score> <grade>
OK UPDATE <id> <score> <grade>
OK DEL <id>
OK UNDO <action> <id>
RATE <id> <score> <grade> <enemy> <skill> <time>
TOP <shown>
<rank> <id> <score> <grade>
STATS count=<n> total=<sum> avg=<floor> min=<min> max=<max> S=<n> A=<n> B=<n> C=<n> D=<n>
```

For an empty roster, `STATS` prints `min=0 max=0 avg=0`. `TOP` always prints its header even when no quest matches.

## Errors

All invalid input is reported on standard output as `ERR <CODE>` and never changes state. Supported codes include `UNKNOWN_CMD`, `ARG_COUNT`, `BAD_ID`, `BAD_NUM`, `BAD_RANGE`, `DUP_ID`, `NOT_FOUND`, `EMPTY_HISTORY`, `BAD_GRADE`, and `BAD_K`. Exit status remains 0.
