# Culture Discovery CLI

Culture Discovery maintains a catalog of cultural entries. Each entry has an
identifier, title, region, kind, quality score, popularity score, and visit
count. All arithmetic is exact integer arithmetic.

## Protocol

Read whitespace-separated commands from standard input, one command per line.
Blank lines are ignored. `EOF` or the command `QUIT` terminates with status 0.
Invalid commands print one `ERR <CODE>` line and processing continues.

## Commands

- `ADD id title region kind quality popularity visits`
- `UPDATE id field value` where field is title, region, kind, quality,
  popularity, or visits.
- `DELETE id`
- `UNDO`
- `LIST region kind min_quality limit`
- `RANK k region kind`
- `STATS region kind`

`region` and `kind` filters accept `*` as a wildcard. Kinds are `food`,
`fashion`, `tradition`, and `music`. Quality and popularity are in `0..100`;
visits are in `0..1000000000`; the catalog holds at most 1000 entries.

LIST sorts by quality descending, popularity descending, visits descending,
then identifier ascending. RANK uses score `quality * 100 + popularity`, then
quality, popularity, visits, and identifier as tie-breakers. STATS reports
count, quality total, floor average quality, lower median quality, maximum
quality, visit total, floor average visits, lower median visits, and the number
of distinct regions.

## Errors

`ERR ARGS`, `ERR UNKNOWN_COMMAND`, `ERR BAD_ID`, `ERR BAD_TITLE`,
`ERR BAD_REGION`, `ERR BAD_KIND`, `ERR BAD_INT`, `ERR RANGE`,
`ERR BAD_FIELD`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR FULL`, and
`ERR EMPTY_HISTORY` are emitted on stdout with exit status 0.
