# SportGame Match Analysis — line protocol spec

Pure stdin -> stdout. Blank lines and lines whose first non-space char is `#`
are ignored. Every command consumes one line. All integer arithmetic, no
floating point. Invalid input never aborts the loop: it prints `ERR <CODE>`.
`EXIT` or `QUIT` prints `BYE` and returns exit code 0; EOF also returns 0.

## Lexing

* Trim surrounding whitespace; split on runs of spaces/tabs.
* Lines longer than 512 characters print `ERR LINE_TOO_LONG`.
* First token is the command, matched case-insensitively (upper-cased).
* Remaining tokens must be `key=value`; keys are lower-cased, values keep
  their spelling. Missing `=`, empty key or empty value -> `ERR BAD_ARG`.
* Duplicate key -> `ERR BAD_ARG`; unknown key for a command -> `ERR UNKNOWN_FIELD`;
  missing required key -> `ERR MISSING_FIELD`.
* Integers are optional `+`/`-` followed by 1..9 digits (magnitude <= 999999).
  Anything else -> `ERR BAD_INT`.
* Match id: 1..12 chars from `[A-Za-z0-9_-]`, normalised to upper case.
* Sport / team token: 1..16 chars from `[A-Za-z0-9_-]`, normalised to lower case.
  Bad shape -> `ERR BAD_ARG`.

## Domain

A match is `{id, sport, home, away, status, goals, assists, minutes}`.
`status` is `pending` (metrics absent) or `recorded`.
Field bounds: goals 0..99, assists 0..99, minutes 0..999.
Performance score (recorded only):
`score = goals * 400 + assists * 250 + minutes * 5`.
Verdict: pending -> `PENDING`; score >= 20000 -> `ELITE`;
>= 12000 -> `STRONG`; >= 6000 -> `SOLID`; otherwise `DEVELOPING`.

## Commands

`REGISTER match= sport= home= away=` -> `OK REGISTERED <ID> sport=<s> home=<h> away=<a>`
Duplicate id -> `ERR DUPLICATE_ID`. Appends a "absent" snapshot to the journal.

`RECORD match= goals= assists= minutes=` -> `OK RECORDED <ID> goals=<g> assists=<a> minutes=<m> score=<score>`
Requires an existing pending match (`ERR NOT_FOUND`, `ERR STATE_CONFLICT`).
Out-of-range value -> `ERR RANGE`.

`UPDATE match= field= value= [mode=set|delta]` -> `OK UPDATED <ID> <field>=<new> score=<score>`
`field` is goals/assists/minutes (`ERR UNKNOWN_FIELD`), mode defaults to `set`.
Set replaces the value (0..bound); delta adds a signed value and the result must
stay in 0..bound (`ERR RANGE`). Requires a recorded match.

`REMOVE match=` -> `OK REMOVED <ID>`; missing id -> `ERR NOT_FOUND`.

`ROLLBACK [n=<1..99>]` -> `OK ROLLED_BACK n=<n> journal=<remaining>`
Undoes the n most recent journalled mutations in reverse order. Empty journal ->
`ERR EMPTY_JOURNAL`; n larger than the journal -> `ERR RANGE`.
Rollback itself is not journalled. Journal capacity is 128 (oldest dropped).

`FILTER [sport=] [status=all|pending|recorded] [min_goals=] [max_goals=]
[min_score=] [max_score=] [sort=score|goals|assists|minutes|id|sport]
[order=asc|desc] [limit=<0..100>]`
-> `OK FILTER count=<n>` then one line per match:
`MATCH <ID> sport=<s> status=<st> goals=<g> assists=<a> minutes=<m> score=<score>`
Absent metrics print `-`; pending score also prints `-`.
Metric predicates only match recorded rows. `limit=0` means no limit.
Sorting is multi-key: primary field in the requested direction, then score
descending, then id ascending. For metric sorts a pending row has value -1.
`min > max` -> `ERR RANGE`.

`REPORT scope=all` (default) -> `OK STATS count=<n> recorded=<r> pending=<p>`,
`TOTAL_SCORE <sum>`, `MEAN <floor>`, `MEDIAN <int>`, `P90 <int>`, `MAX <int>`,
`MIN <int>`, `OUTLIERS <k>`, `SPORTS <k>`, then for each sport name ascending
`SPORT <name> count=<c> recorded=<r> mean=<floor>`.
Median of an even count is `(a+b)//2`. P90 index is `(ceil(0.9*n))-1`, clamped.
Outlier = score > mean and score * 100 >= mean * 175 (integer, non-negative).
No recorded rows -> all numeric values 0.

`REPORT scope=match match=` -> `OK REPORT <ID>`, `SPORT <s>`,
`TEAMS <home> vs <away>`, `STATUS <st>`, `METRICS goals=<g> assists=<a> minutes=<m>`,
`SCORE <score>`, `RANK <rank>/<total>`, `PERCENTILE <bp>`, `VERDICT <V>`.
Rank (1-based) = 1 + number of recorded scores strictly greater. Total = number
of recorded matches. Percentile = `(10000 * strictly_lower_scores) // (total-1)`,
or 10000 when total == 1. Pending: metrics `-`, rank `-`, percentile 0.

Any other command -> `ERR UNKNOWN_COMMAND`. `REPORT scope=` not all/match ->
`ERR BAD_ARG`.

## Exit and output rules

All errors exit 0 and the loop continues. `BYE` is printed once on EXIT/QUIT.
No timing, randomness, files or network.
