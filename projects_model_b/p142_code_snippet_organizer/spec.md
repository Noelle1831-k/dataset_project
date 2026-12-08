# Code Snippet Organizer — Model-B line protocol

Pure `stdin` -> `stdout`. One command per line, whitespace separated
`key=value` fields. Blank lines are ignored, `EOF`/`EXIT`/`QUIT` exit `0`.
Every malformed line answers `ERR <CODE>` on a single line and the session
stays alive.

## Entity

A snippet has `id`, `lang`, `tags`, `score` (quality basis points `0..10000`),
`size` (bytes `1..1000000`) and `version` (starts at `1`, grows on `UPDATE`).

* `id` — 1..24 chars from `a-z 0-9 _ -`
* `lang` — one of `c cpp go java js py rs sql`
* `tags` — 1..4 unique tags, each 1..12 chars `a-z 0-9 _ -`, stored sorted

## Commands

`REGISTER id= lang= tags= score= size=`
  -> `OK REGISTER id=<id> v=1 total=<n>` | `ERR SYNTAX|ARG|EXISTS`

`UPDATE id= [score=] [tags=]` (at least one of score/tags)
  -> `OK UPDATE id=<id> v=<ver> score=<score> tags=<csv>` | `ERR SYNTAX|ARG|NOT_FOUND`

`REMOVE id=`
  -> `OK REMOVE id=<id> total=<n>` | `ERR SYNTAX|NOT_FOUND`

`ROLLBACK n=`
  -> `OK ROLLBACK applied=<k> total=<n>` | `ERR SYNTAX|ARG|EMPTY|RANGE`
  Undoes the last `n` journal entries in reverse order. `n` must be `1..4096`
  and may not exceed the journal depth.

`FILTER [lang=] [tag=] [min=] [max=] [sort=score|id|size] [order=asc|desc] [limit=0..50]`
  -> `RESULT count=<matched> shown=<k>` then `<rank>|<id>|<lang>|<score>|<size>|<tags>`
  Defaults: `sort=score`, `order=desc`, `limit=10`. The primary key follows
  `order`; ties always resolve by ascending `id`.

`LEADERBOARD k=1..20`
  -> `LEADERBOARD k=<k> n=<k'>` then `<rank>|<id>|<score>|<lang>`
  Ordered by descending `score`, ties by ascending `id`.

`REPORT`
  -> `REPORT count=<n> langs=<d> mean=<m> median=<md> p90=<p> outliers=<o>`
  then `LANGS <lang>=<count> ...` sorted by language name.
  All statistics are integer-only: `mean` is a floored sum division,
  `median` is the middle value (floored pair mean for even counts),
  `p90` uses nearest-rank `((9*n+9)//10)-1`, and an outlier is any snippet
  whose `score*4 < mean*3`.

Any other verb -> `ERR UNKNOWN`.
