# Language Phrasebook Generator (Model B)

Headless stdin/stdout protocol. One command per line. Blank lines are ignored.
All validation errors print `ERR <CODE>` and do not stop the session. Integers are
signed decimal without `+`, at most 9 digits, and every numeric range is inclusive.

## State

A phrasebook has `id` (1..10 ASCII alphanumerics), `level` (1..5), `goal` in
`travel|study|work|daily`, ordered phrases, and a monotonically growing phrase id.
A phrase has `pid`, `text` (1..12 alphanumerics), `cat` in
`greet|dine|transit|shop|help`, `level` 1..5, `attempts`, and `correct`.
The registry holds at most 128 books; a book holds at most 16 phrases.

## Commands

- `REGISTER id=<id> level=<1..5> goal=<goal>` creates a book.
- `ADD id=<id> text=<word> cat=<cat> [level=<1..5>]` adds a phrase; level defaults 1.
- `UPDATE id=<id> [level=<1..5>] [goal=<goal>]` changes at least one field.
- `REMOVE id=<id> [pid=<pid>]` removes a phrase when pid is given, else the book.
- `QUIZ id=<id> pid=<pid> ok=<0|1>` records one attempt and one correct answer when ok=1.
- `LEADERBOARD [top=<1..50>] [category=<cat>] [level=<1..5>]` filters and ranks.
- `ROLLBACK n=<1..100>` restores the last n recorded mutations.
- `EXIT` or `QUIT` (no fields) terminates with status 0; EOF also terminates.

## Outputs

`OK REGISTER <id> level=<n> goal=<g>`
`OK ADD <id> pid=<pid> cat=<cat> level=<n>`
`OK UPDATE <id> level=<n> goal=<g>`
`OK REMOVE book=<id>` or `OK REMOVE <id> pid=<pid>`
`OK QUIZ <id> pid=<pid> attempts=<n> correct=<n>`
`OK ROLLBACK restored=<n> depth=<remaining>`
Each leaderboard row is `TOP <rank> <id> mastery=<bp> phrases=<n> level=<n>`.
The final aggregate is `SUMMARY count=<n> mean=<bp> median=<bp> max=<bp> min=<bp>`.
Mastery basis points equal `0` when there are no attempts, otherwise
`floor(correct * 10000 / attempts)`. Ranking is mastery descending, phrase count
descending, level descending, then id ascending. Mean and even-median are floor
integer averages. Filters select books, not just rows; category matches any phrase.

## Error codes

`SYNTAX` malformed token or command shape, `ARG` missing/extra/duplicate field or
bad range, `EXISTS` duplicate book id, `NOT_FOUND` unknown book or phrase,
`EMPTY` rollback on an empty journal, `LIMIT` registry or phrase capacity.
Unknown commands produce `ERR SYNTAX`.
