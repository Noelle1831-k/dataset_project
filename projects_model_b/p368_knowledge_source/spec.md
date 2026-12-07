# Knowledge Source (Model B)

Line protocol over stdin/stdout. Commands are case-insensitive; keys are
lower-case `key=value`; blank lines are ignored. `EXIT` or `QUIT` exits 0.
Every invalid line prints one `ERR <CODE>` and processing continues with
exit code 0.

Entities: `id` (1-12 uppercase letters/digits/underscore), `title` and
`category` (case-insensitive word tokens, retained as entered), `pages`
(1..100000), `quality` (0..1000). Highlight ranges are `[start,end)` with
`0 <= start < end <= pages`; overlapping intervals count once in coverage.

Commands:
- `REGISTER id= title= category= pages= quality=`
- `UPDATE id= field=title|category|pages|quality value=`
- `REMOVE id=`
- `HIGHLIGHT id= start= end=` (prints coverage in basis points)
- `SEARCH [category=] [min_quality=] [max_pages=] [sort=id|title|category|pages|quality] [order=asc|desc] [limit=]`
- `REPORT` (integer basis-point means, exact median, top category, coverage)
- `ROLLBACK steps=`

Error codes: `SYNTAX`, `ARG`, `DOMAIN`, `DUPLICATE`, `NOT_FOUND`,
`ROLLBACK_RANGE`.
