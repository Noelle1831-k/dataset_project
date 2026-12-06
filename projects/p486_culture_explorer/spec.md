# Culture Explorer — CLI Specification

Line protocol over stdin/stdout. One command per line, whitespace separated.
Blank lines are ignored. `QUIT` (alone) or end of input exits with code 0.
Every invalid command prints exactly one `ERR <CODE>` line and execution continues.
All numeric fields are integers; no floating point is used anywhere.

## Records

A work record is `id medium culture year score`:

- `id` — 1..24 chars from `[A-Za-z0-9_-]`, unique.
- `medium` — one of `LIT`, `MUS`, `ART`, `FILM`.
- `culture` — 1..32 chars from `[A-Za-z0-9_-]`.
- `year` — integer in `[1000, 2100]`.
- `score` — integer in `[0, 100]` (curation score).

## Commands

`ADD <id> <medium> <culture> <year> <score>`
Validates in order: ARGC, ID, MEDIUM, CULTURE, YEAR, SCORE, then duplicate id.
Output: `OK ADD <id> <total_records>`.

`UPDATE <id> <score>`
Validates ARGC, ID, SCORE, then record existence. Output: `OK UPDATE <id> <old> <new>`.

`DEL <id>`
Validates ARGC, ID, then existence. Output: `OK DEL <id> <score>`.

`UNDO`
Reverts the most recent successful ADD/UPDATE/DEL. Output:
`OK UNDO ADD <id>`, `OK UNDO UPDATE <id>`, or `OK UNDO DEL <id>`.
Empty stack: `ERR NO_UNDO`.

`LIST <medium|*> <culture|*>`
Rows are sorted by id ascending (byte order). Output:
```
LIST <n>
ROW <id> <medium> <culture> <year> <score>
```

`RANK <medium|*> <k>`
Orders by score descending, then year descending, then id ascending.
`k` must be an integer in `[1, 1000]`; only `min(k, available)` rows are printed.
```
RANK <n>
POS <position> <id> <score> <year>
```

`STATS`
```
STATS <total> <distinct_cultures> <sum> <mean> <median> <best>
M LIT <count> <sum> <mean> <median> <best>
M MUS ...
M ART ...
M FILM ...
```
`mean` is floor(sum / count) for non-negative scores. `median` is the lower
median: the element at index `(count - 1) // 2` of the ascending score list.
Empty groups report `0` for sum, mean, median and best.

## Error codes
`ARGC`, `CMD`, `ID`, `MEDIUM`, `CULTURE`, `YEAR`, `SCORE`, `K`, `DUP_ID`,
`NO_ID`, `NO_UNDO`. Unknown commands print `ERR CMD`.
