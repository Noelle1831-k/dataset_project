# Culture Explorer (Model B)

Line protocol over stdin/stdout. Blank lines are ignored; commands are case-insensitive.
Tokens are whitespace separated. All numbers are integers. Invalid input prints a single
`ERR <CODE>` line and execution continues. `EXIT`, `QUIT`, or EOF exits with status 0.

Commands:
- `REGISTER id title medium culture year score` -> `OK REGISTER id`
- `UPDATE id score year` -> `OK UPDATE id`
- `REMOVE id` -> `OK REMOVE id`
- `ROLLBACK n` -> `OK ROLLBACK n`
- `FILTER medium culture min_score` -> item lines or `EMPTY` (`*` wildcard)
- `LEADERBOARD k` -> rank lines or `EMPTY`
- `REPORT` -> `REPORT count=<n> avg=<a> median=<m> cultures=<c>`
- `INSPECT id` -> `ITEM id|title|medium|culture|year|score`
- `EXIT` / `QUIT`

Mediums: book, music, art, film. Score 0..100, year 1000..2100. IDs are 1..32
alphanumeric/underscore characters. Duplicate IDs fail with `ERR DUP`; unknown IDs
with `ERR NOT_FOUND`; malformed tokens with `ERR BAD_ARG`; unknown commands with
`ERR SYNTAX`; empty result sets with `EMPTY`. Rollback uses LIFO snapshots; an
out-of-range count gives `ERR EMPTY` without changing state. Item listings sort by
score descending then id ascending. Leaderboard uses score descending, year ascending,
then id ascending.
