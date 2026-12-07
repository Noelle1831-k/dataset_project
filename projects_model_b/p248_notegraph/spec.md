# NoteGraph CLI Specification (Model B)

NoteGraph is a deterministic, headless mind-map graph. Input is read from stdin,
one command per line. Blank lines are ignored. Every line produces either an
`OK ...`/result record or exactly one `ERR <CODE>` line. Invalid input never
changes state and never makes the process exit non-zero. `EXIT`, `QUIT`, or EOF
ends the session with status 0.

## Values

- `id`: 1-32 characters from `A-Z a-z 0-9 _ -`; case-sensitive.
- `label`: 1-48 characters from `A-Z a-z 0-9 _ . : -`; case-sensitive.
- `color`: `blue`, `green`, `red`, `amber`, `violet`, `gray` (lowercase).
- `weight`: integer `0..100`.
- Arguments use `key=value`; keys are lowercase. Duplicate or unknown keys are errors.

## Commands

`ADD id=<id> label=<label> [color=<color>] [weight=<n>]`
Adds a node. Defaults: `color=blue`, `weight=50`. Output `OK ADD id=<id>`.

`LINK src=<id> dst=<id> label=<label> [weight=<n>]`
Adds a directed, uniquely-keyed link. Default weight 10. Self links are invalid.
Output `OK LINK src=<id> dst=<id> weight=<n>`.

`UPDATE id=<id> [label=<label>] [color=<color>] [weight=<n>]`
Changes present fields; at least one field is required. Output `OK UPDATE id=<id>`.

`REMOVE id=<id>`
Removes the node and every incident link. Output `OK REMOVE id=<id> edges=<count>`.

`ROLLBACK steps=<n>` (`1..1000`)
Restores the state before the `n` most recent successful mutations. A rollback
is not itself journaled. Output `OK ROLLBACK steps=<n>`.

`FILTER [color=<color>] [min_weight=<n>] [max_weight=<n>] [sort=id|weight] [order=asc|desc] [limit=<n>]`
Filters inclusively. Defaults: `sort=id`, `order=asc`, `limit=20`; limit range
`1..100`. Output `OK FILTER total=<matched> shown=<shown>` followed by up to
`limit` lines `NODE id=<id> label=<label> color=<color> weight=<n>`. The primary
sort key is followed by `id` ascending as a deterministic tie-break.

`REPORT [limit=<n>]`
Reports aggregate statistics and an influence leaderboard. Default and maximum
limit is 3 and 10. Output one
`STATS nodes=<n> edges=<m> weight_sum=<s> weight_mean=<mean> weight_median=<med> weight_p90=<p90> outliers=<n>`
line, then `RANK rank=<r> id=<id> score=<score> in=<in-degree> out=<out-degree>`
for each ranked node. The mean is non-negative integer floor division; the
median is the lower median. `p90` uses nearest-rank. An outlier is a node with
weight strictly greater than 80. Influence score is
`2*node_weight + sum(incoming link weights) + sum(outgoing link weights)`;
ranking is score descending, then id ascending.

`EXIT` / `QUIT`: no arguments, stop with status 0.

## Error Codes

`ERR SYNTAX` malformed token/duplicate/unknown key or disallowed arguments;
`ERR BAD_ARG` invalid value/range/type/self-link;
`ERR NOT_FOUND` missing node;
`ERR EXISTS` duplicate node or directed link;
`ERR EMPTY` rollback history empty;
`ERR UNKNOWN_CMD` unrecognized command.
