# Science Notes — Model-B CLI Contract

Input is UTF-8 lines on stdin. Each non-blank line is one command of the form
`COMMAND key=value ...`. Empty lines are ignored. `EXIT`, `QUIT`, or `EOF`
ends the process with status 0. Every rejected line prints one `ERR <CODE>`
line and processing continues. Successful lines print canonical ASCII records.

## Commands
- `CREATE book=<id> subject=<word> title=<word>` registers a notebook.
- `NOTE nid=<id> book=<id> kind=text|image|diagram words=<int>
  tags=<a,b> bookmark=<0|1> highlight=<0|1>` adds a note. `tags`,
  `bookmark`, and `highlight` are optional (defaults `-`, 0, 0).
- `UPDATE nid=<id> [words=<int>] [tags=<a,b|->] [bookmark=<0|1>]
  [highlight=<0|1>]` changes supplied fields; at least one must be supplied.
- `REMOVE nid=<id>` deletes an active note.
- `ROLLBACK steps=<int>` restores the state before the last N mutations.
  If fewer mutations are retained, all retained mutations are undone.
- `QUERY mode=filter|top|stats ...` runs a deterministic read-only report.
- `EXIT` stops successfully.

Identifiers match `[A-Za-z][A-Za-z0-9_-]{0,15}`; subject/title/tag tokens are
shorter word tokens. Words range 0..250000. At most four unique tags are held.
Scores are exact integers:
`score = words*10 + bookmark*40 + highlight*25 + kind_bonus`,
where kind bonuses are text=5, image=3, diagram=1.

## Query forms
- `QUERY mode=filter [book=<id|*>] [kind=<kind|*>] [tag=<tag|*>]
  [minwords=<0..250000>] [maxwords=<0..250000>] [sort=nid_asc|words_asc|
  words_desc|score_desc] [limit=<0..1000>]`
  Prints `RESULT mode=filter count=<shown> total=<matched>`, then
  `NOTE nid=... book=... kind=... words=... tags=<a,b|-> bookmark=...
  highlight=... score=...` rows sorted by the requested key with `nid`
  ascending as the tie-breaker. Defaults: all books/kinds/tags, 0..250000,
  `nid_asc`, limit 10.
- `QUERY mode=top [book=<id|*>] [kind=<kind|*>] [limit=<0..1000>]`
  Prints `RESULT mode=top count=<shown> total=<matched>` then
  `RANK rank=<n> nid=... book=... score=... words=...` ordered by descending
  score and ascending `nid`. Defaults: all, limit 5.
- `QUERY mode=stats [book=<id|*>]` prints one line
  `STATS notes=<n> books=<n> words_total=<n> mean=<n> median=<n> p90=<n>
  top_subject=<word|-> top_nid=<id|->`. Mean is non-negative floor division;
  median is the lower median; p90 uses nearest-rank on ascending words.
  `top_subject` is the subject with greatest total words (lexical tie-break);
  `top_nid` is the best-scored note (lexical tie-break). Empty data prints
  zeros and `-`.

## Error codes
`ERR SYNTAX`, `ERR BAD_ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR DUPLICATE`.
Domain checks happen before mutation, so a failed command never changes state
or consumes a rollback snapshot. Revision counters are monotonic and appear as
`rev=<n>` on mutation successes.
