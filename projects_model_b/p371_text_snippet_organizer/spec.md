# Text Snippet Organizer (Model-B)

A flat stdin/stdout line protocol. Blank lines are ignored. Commands are case-insensitive;
argument keys are lowercase and every non-command token must be `key=value`. All failures
print one `ERR <CODE>` line and keep exit status 0.

## State and score
A snippet has `id`, `title`, `body`, `description`, sorted lowercase unique `tags`, a
revision counter and a monotonic creation sequence. Its deterministic utility score is
`3*len(title) + 2*len(body) + len(description) + 11*tag_count`; lengths are byte counts
of the ASCII tokens. Natural tie-break is always ascending id.

## Commands
- `REGISTER id= title= body= tags=a,b` plus optional `desc=`.
- `UPDATE id= [title=] [body=] [tags=] [desc=]`, at least one replacement field.
- `REMOVE id=`.
- `ROLLBACK steps=N` (default 1); reverts the last N mutations atomically.
- `SEARCH [tag=] [term=] [min_len=] [max_len=] [sort=score|id|title|len] [order=asc|desc] [limit=]`.
- `REPORT [top=]`: count/chars/mean/median, nearest-rank p25/p50/p75/p90, tag
  aggregate, outliers above `2*mean`, and a score-ranked top list.
- `INSPECT id=`.
- `EXIT` or `QUIT` returns 0 immediately.

## Error codes
`SYNTAX` malformed token or unknown command; `ARG` bad type/range/attribute value;
`EXISTS` duplicate id; `NOT_FOUND` missing id; `EMPTY` impossible rollback; `FULL`
capacity reached. The capacity is 512 records; the journal retains 256 mutations.
