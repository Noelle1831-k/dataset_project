# Culture Discovery — Model B line protocol

The engine reads whitespace-separated `key=value` records from stdin, one command
per line. Blank lines are ignored. `EXIT` and `QUIT` stop with status 0.

## Item fields

| field | rule |
|---|---|
| id | slug (1..16 chars: letters, digits, `_`, `-`) |
| region | slug (1..16 chars) |
| medium | one of `food`, `fashion`, `tradition`, `music` |
| title | slug (1..32 chars) |
| score | integer 0..10000 |
| year | integer 1000..2100 |
| tags | comma-separated slugs, at most 4, or `-` for none |

## Commands

`REGISTER id= region= medium= title= score= year= [tags=]`
Creates an item uniquely. Success:
`OK REGISTER id=C001 version=1 tier=landmark`

`UPDATE id= [region=] [medium=] [title=] [score=] [year=] [tags=]`
Requires at least one mutable field and an existing id.

`REMOVE id=`
Deletes an existing item.

`ROLLBACK version=N`
Restores journal snapshot N (0 is the empty initial state) and records the
restored state as a new version.

`SEARCH [region=] [medium=] [tag=] [min_score=] [max_score=]
[year_from=] [year_to=] [sort=score_desc|score_asc|year_asc|id_asc] [limit=]`
Prints `SEARCH matched=M shown=K` followed by canonical `ITEM` rows.
Default sort is `id_asc`; default limit is 100.

`REPORT [group=region|medium]`
Prints one `GROUP` row per group, sorted by key. Mean is floor integer division.
Median uses floor `(low + high) / 2` for even counts. The p90 uses nearest-rank
index `ceil(90*n/100)-1`.

Errors are exactly `ERR BAD_ARG`, `ERR NOT_FOUND`, `ERR CONFLICT`, `ERR RANGE`
or `ERR UNKNOWN`, always followed by continued processing and final exit code 0.
