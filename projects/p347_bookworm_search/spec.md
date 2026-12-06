# BookWorm Search — CLI Protocol

Line protocol on stdin/stdout. Blank lines are ignored. `QUIT` or EOF exits with code 0.
All output lines are pipe-delimited for text fields. Every invalid request prints
`ERR <CODE>` and the engine keeps running with exit code 0.

## Commands

| Command | Syntax | Success output |
|---|---|---|
| ADD | `ADD id\|title\|author\|year\|pages\|rating\|tags` | `OK ADD <id>` |
| UPDATE | `UPDATE id\|field\|value` | `OK UPDATE <id>\|<field>\|<old>\|<new>` |
| DEL | `DEL id` | `OK DEL <id>` |
| UNDO | `UNDO` | `OK UNDO <op>\|<id>` |
| SEARCH | `SEARCH mode\|query` | `RESULT <n>` + `BOOK ...` lines |
| TOP | `TOP k` or `TOP k\|tag` | `RANK <n>` + `RANK <pos>\|<id>\|<score>` |
| STATS | `STATS` or `STATS tag` | `STATS n\|pages\|avg\|median\|miny\|maxy\|tag` |

`BOOK` line: `BOOK <id>|<title>|<author>|<year>|<rating>|<pages>|<tags>|<score>`.
`tags` is a comma-joined list or `-` when empty. Titles/authors may contain
spaces but not `|`. Tags are lowercase `[a-z0-9-]{1,16}`, at most 4, sorted,
comma-joined; `-` means no tags.

## Validation

- id: `[A-Za-z0-9][A-Za-z0-9_-]{0,23}`, unique, library capacity 2000.
- year: digits only, 1000..2100. pages: 1..100000. rating basis points: 0..10000.
- title/author: 1..40 printable ASCII chars, trimmed, `|` forbidden.
- update field: `title`, `author`, `year`, `pages`, `rating`, `tags`.
- SEARCH mode: `title`, `author`, `tag`, `any`; query 1..40 chars.
- TOP k: 0..100.
- UNDO is a stack limited to 500 mutations; `ERR EMPTY_HISTORY` when drained.

## Score

`score = rating * 2 + (year >= 2000 ? (year - 2000) * 5 : 0) + min(pages // 15, 20)`.

Ranking order: score descending, then id ascending (lexicographic).

## Statistic queries

`avg` = floor(sum(rating) / n), `median` = middle page count with floor average of
the two middles, `top_tag` = most frequent tag with lexicographic tie-break or `-`.
Empty selection prints `STATS 0|0|0|0|0|0|-`.

## Error codes

`SYNTAX`, `ARG_COUNT`, `BAD_ID`, `BAD_FIELD`, `BAD_VALUE`, `BAD_MODE`,
`BAD_RANGE`, `DUP_ID`, `NOT_FOUND`, `LIMIT`, `EMPTY_HISTORY`.
