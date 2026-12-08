# Quest Difficulty Generator — Model B specification

## Protocol

The engine reads one command per line from standard input until `EXIT`, `QUIT`, or EOF.
Blank lines are ignored. Every malformed or rejected command prints one `ERR <CODE>`
line and processing continues with exit status 0. Commands and field keys are
case-sensitive; values are canonical ASCII tokens delimited by whitespace.

Fields use the form `key=value`. Unknown keys, duplicate keys, missing required
keys, and extra tokens produce `ERR SYNTAX`. Numeric fields are base-10 integers
without fraction or exponent notation.

## Quest entity

A quest is `id` (1-16 characters from `A-Z a-z 0-9 _ -`), plus four integer
attributes: `power` 0..999, `skill` 0..999, `time` 1..240, and `tier` 1..5.
All attributes default respectively to 0, 0, 240, and 1 when omitted from
`REGISTER`. The derived difficulty score is exact non-negative integer
arithmetic:

```
base        = (power * 40 + skill * 30) // 100
urgency     = ((240 - time) * 15) // 100
tier_bonus  = (tier - 1) * 40
score       = base + urgency + tier_bonus
```

Grades use inclusive upper bounds: `EASY` for score <= 150, `NORMAL` for
<= 350, `HARD` for <= 600, otherwise `EPIC`.

## Commands

### REGISTER `id=<id>` [`power=<n>`] [`skill=<n>`] [`time=<n>`] [`tier=<n>`]

Adds a unique quest. Success:
`OK REGISTER id=<id> score=<n> grade=<GRADE> revision=<n>`.
Duplicate id: `ERR DUPLICATE`.

### UPDATE `id=<id>` [`power=<n>`] [`skill=<n>`] [`time=<n>`] [`tier=<n>`]

Replaces supplied attributes and recomputes score. At least one attribute is
required. Success:
`OK UPDATE id=<id> score=<n> grade=<GRADE> revision=<n>`.
Missing id: `ERR NOT_FOUND`.

### REMOVE `id=<id>`

Deletes a quest and records an undo action. Success:
`OK REMOVE id=<id> remaining=<count> revision=<n>`.
Missing id: `ERR NOT_FOUND`.

### ROLLBACK [`steps=<n>`] (default 1)

Reverses the last `steps` successful mutations. If fewer actions exist, all
available actions are reversed. The current revision becomes the number of
remaining actions. Success:
`OK ROLLBACK steps=<restored> revision=<n> restored=<restored>`.

### FILTER [`tier=<n>`] [`min_score=<n>`] [`max_score=<n>`] [`grade=<GRADE>`]

Returns matching quests sorted by score descending, then id ascending:
`OK FILTER count=<n>` followed by
`QUEST id=<id> score=<n> grade=<GRADE> tier=<n>` lines. An empty result still
prints the count line. `min_score > max_score` is `ERR BAD_ARG`.

### REPORT [`id=<id>`]

With an id, prints details:
`OK REPORT id=<id> score=<n> grade=<GRADE> power=<n> skill=<n> time=<n> tier=<n>`.
Without an id, prints aggregate statistics over all quests:
`OK REPORT count=<n> mean=<n> median=<n> p90=<n> min=<n> max=<n>`.
The mean is floor division, the median is the middle score or floor average of
the two middle scores, the 90th percentile is nearest-rank, and empty aggregates
are all zero.

### EXIT / QUIT

Prints `OK BYE` and terminates with status 0. Any fields produce `ERR SYNTAX`.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN_CMD`, `ERR DUPLICATE`, and
`ERR NOT_FOUND`. Invalid commands never terminate the session.
