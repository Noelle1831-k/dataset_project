# Quest Difficulty Generator

Pure stdin/stdout protocol engine. Blank lines are ignored. Commands are case-sensitive
in examples but command words are matched case-insensitively. Every invalid operation
prints one `ERR <CODE>` line and leaves state unchanged; the process still exits 0.

## Commands

- `INIT [capacity]` reset the roster and history. Capacity defaults to 100 and must be 1..200.
- `ADD id tier enemy skill time` insert a unique quest.
- `UPDATE id field value` change `tier`, `enemy`, `skill`, or `time`, then recompute.
- `DELETE id` remove a quest.
- `UNDO` restore the state before the most recent ADD, UPDATE, or DELETE.
- `QUERY id` print one quest.
- `LIST tier|ALL` list matching quests sorted by id.
- `TOP k` rank by score descending, then id ascending.
- `STATS` print aggregate score and grade distribution.
- `QUIT` print `OK BYE` and exit; EOF also exits 0.

## Ranges and scoring

`tier` is 1..5, `enemy` is 1..1000, `skill` is 1..1000, `time` is 1..300.
`score = tier * 40 + enemy * 3 + skill * 2 + (300 - time)`.
Grades: score < 1000 Easy, < 1800 Normal, < 2600 Hard, otherwise Epic.
IDs match `[A-Za-z][A-Za-z0-9_]{0,15}`.

## Output

Successful writes return `OK <ACTION> <id> <score> <grade>`.
`QUERY` returns `OK QUEST id tier enemy skill time score grade`.
`LIST` returns `OK LIST n` then `QUEST ...` lines. `TOP` returns `OK TOP n` then
`RANK pos id score grade` lines. `STATS` prints count, total, floor average, median,
minimum, maximum, and grade counts. Error codes are `SYNTAX`, `ARG`, `RANGE`,
`DUPLICATE`, `CAPACITY`, `NOT_FOUND`, `NO_UNDO`.
