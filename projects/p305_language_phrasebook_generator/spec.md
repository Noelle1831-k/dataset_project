# Language Phrasebook Generator — CLI Contract

Line protocol on stdin, one reply block on stdout per command. Blank lines are
ignored, `QUIT` or EOF terminates with exit code 0. Every invalid input yields a
single `ERR <CODE>` line and the engine keeps running (exit code stays 0).

## State

A phrasebook holds phrase records keyed by a unique id. A record is

    id (identifier)  cat (category)  level (1..5)  mastery (0..100)  text (token)

Categories, in canonical print order:
`greeting`, `dining`, `transport`, `shopping`, `emergency`, `custom`.
Goals: `travel`, `fluency`, `business`, `exam`.

Identifiers: 1..24 chars, ASCII alphanumeric plus `_` and `-`, first char
alphanumeric. Text tokens: 1..32 chars, ASCII alphanumeric plus `_`.

A bounded undo journal keeps the last 64 mutations. Every successful mutation
records the *previous* record image (or "absent") so `UNDO` can replay the
inverse transition exactly, including deletion restore.

## Commands

### ADD <id> <cat> <level> <text>
Creates a phrase with mastery 0. Replies `OK ADD <id>`.
Errors: `ERR SYNTAX`, `ERR ID`, `ERR CAT`, `ERR LEVEL`, `ERR TEXT`, `ERR DUP`,
`ERR FULL` (when 4096 phrases are already stored).

### UPD <id> <field> <value>
Fields: `cat` (category), `level` (1..5), `mastery` (0..100), `text` (token).
Replies `OK UPD <id>`.
Errors: `ERR SYNTAX`, `ERR ID`, `ERR FIELD`, `ERR NOENT`, `ERR CAT`,
`ERR LEVEL`, `ERR VALUE`, `ERR TEXT`. Validation order is id, field, existence,
then the value of the field.

### DEL <id>
Removes the phrase. Replies `OK DEL <id>`. Errors: `ERR SYNTAX`, `ERR ID`,
`ERR NOENT`.

### QUIZ <id> <delta>
Applies a practice delta in [-50, 50]; mastery is clamped into [0, 100].
Replies `OK QUIZ <id> <mastery>`. Errors: `ERR SYNTAX`, `ERR ID`, `ERR ARG`,
`ERR NOENT`.

### LIST <cat|*> <lo> <hi>
Filters by category (or `*`) and by inclusive level range `lo..hi`.
Emits `CNT <n>` then, for each phrase in ascending id order,
`<id> <cat> <level> <mastery> <text>`. Errors: `ERR SYNTAX`, `ERR CAT`,
`ERR ARG`.

### RANK <k> <goal>
Weighted priority score, exact integers:

    score = catWeight[goal][cat] * 10 + mastery * 3 + level * 7

Order by score descending, then id ascending (lexicographic byte order).
Emits `CNT <n>` then `<pos> <id> <score>` for `pos = 1..n`, `n = min(k, size)`.
Errors: `ERR SYNTAX`, `ERR ARG`, `ERR GOAL`.

### PLAN <goal> <budget>
Greedy study plan over the same ordering. Walk the ranked candidates; skip any
phrase whose cost `level * 20 + len(text)` would exceed the remaining budget
(`continue`), and stop as soon as the budget is exhausted (`break`). Emits
`PLAN <count> <cost> <score>` followed by one id per line, in the chosen order.
The plan score is the sum of the individual scores. Errors: `ERR SYNTAX`,
`ERR GOAL`, `ERR ARG`.

### STATS
Emits `TOTAL <n>`, `MASTERED <n>` (mastery >= 80), `AVG <v>` (floor of the
integer mean, 0 when empty), `MEDIAN <v>` (lower median for even sizes: floor of
the two central integers averaged), then one `CAT <cat> <count> <avg>` line for
each of the six categories in canonical order.

### UNDO
Reverts the most recent successful mutation and replies `OK UNDO <op>` where
`<op>` is the original command name. `ERR EMPTY` when the journal is empty.

### Unknown verb
`ERR CMD`.

## Category weights

| cat | travel | fluency | business | exam |
| --- | ------ | ------- | -------- | ---- |
| greeting  | 30 | 12 | 20 | 15 |
| dining    | 25 | 14 | 15 | 18 |
| transport | 25 | 10 |  5 | 12 |
| shopping  | 15 | 11 | 10 | 10 |
| emergency | 20 |  9 |  5 |  8 |
| custom    |  5 | 20 | 30 | 25 |

All arithmetic is non-negative integer arithmetic; there is no floating point
anywhere in the engine.
