# Traffic Assistant — Line Protocol Spec (Model B)

Reads `stdin`, writes `stdout`. One command per non-blank line, words separated by
spaces. The first word is the verb (case-insensitive). Every remaining word must be
`key=value`; keys are case-insensitive and may not repeat. `EOF`, `EXIT` and `QUIT`
terminate the process with exit code `0`. Blank lines are ignored. Invalid input never
aborts the process: a single `ERR <CODE>` line is printed and processing continues.

## Numeric model (exact integers only)

- class base speed: `HWY=100`, `ART=60`, `LOC=30` km/h
- `speed = base * (100 - flow / 10) * (50 + quality / 2) / 10000`, floored, minimum `5`
- `time = length * 3600 / speed` seconds, floored, minimum `1`
- `FASTEST = time`
- `SAFEST = time * 2 + accidents * 300 + (100 - quality) * 50`
- `BALANCED = time + accidents * 120 + (100 - quality) * 20`
- congested threshold: `flow >= 700`

All divisions are floor divisions of non-negative integers.

## Commands

### `REGISTER id=<id> a=<node> b=<node> class=<HWY|ART|LOC> length=<1..100000> [quality=<0..100>]`
Creates a segment with `flow=0 accidents=0`; `quality` defaults to `100`.
`id`/`a`/`b` are `[A-Za-z0-9_-]`, length 1..24 / 1..16. `a` and `b` must differ.
Reply: `OK REGISTER id=<id> count=<n>`

### `UPDATE id=<id> [flow=<0..1000>] [accidents=<0..100>] [quality=<0..100>]`
At least one of the three keys is required. Reply:
`OK UPDATE id=<id> flow=<f> accidents=<n> quality=<q> rev=<rev>`

### `REMOVE id=<id>`
Reply: `OK REMOVE id=<id> count=<n> rev=<rev>`

### `INSPECT id=<id>`
Reply: `SEG id=<id> a=<a> b=<b> class=<C> length=<l> flow=<f> acc=<n> quality=<q> time=<t>`

### `FILTER [class=..] [min_quality=0..100] [max_flow=0..1000] [sort=ID|QUALITY|FLOW|LENGTH|TIME] [order=ASC|DESC] [limit=0..100]`
Ascending order sorts by `(sort_value, id)`; `DESC` reverses that total order.
`limit` defaults to `100`. Reply: `MATCH n=<matched>` then one `SEG ...` per emitted row.

### `ROUTE from=<node> to=<node> [pref=FASTEST|SAFEST|BALANCED]`
Undirected graph over registered segments. Nodes are selected in order `(cost, hops, name)`;
an edge relaxes only on a strictly smaller cost, or equal cost with fewer hops.
`from == to` yields cost `0`, hops `0`. No path yields `ERR NOROUTE`.
Reply: `ROUTE cost=<c> hops=<h> path=<n1>><n2>>...`

### `REPORT`
Three lines, or `ERR EMPTY` when the registry is empty:
```
REPORT count=<n> congested=<n> total_length=<n> rev=<rev>
QUALITY mean_bp=<sum(quality*100)/n> median=<lower median> p90=<idx (n-1)*9/10> spread=<max-min>
FLOW mean=<sum(flow)/n> max=<max> min=<min> accidents=<sum>
```
`median` is `sorted[(n-1)/2]`, `p90` is `sorted[(n-1)*9/10]` (0-based, floored).

### `ROLLBACK [steps=1..50]`
The journal keeps the initial empty snapshot plus one snapshot per mutation.
Rolling back `k` steps restores the snapshot `k` positions earlier and truncates newer
ones; requesting more than the available depth yields `ERR EMPTY`. Reply:
`OK ROLLBACK steps=<k> depth=<d> count=<n> rev=<rev>`

## Error codes
`ERR SYNTAX` unknown verb / malformed token / bad key syntax;
`ERR ARG` missing, duplicate or unknown key, bad type or enum;
`ERR RANGE` numeric value outside its bounds;
`ERR DUP` duplicate segment id;
`ERR NOTFOUND` unknown segment id;
`ERR EMPTY` empty registry or rollback beyond depth;
`ERR NOROUTE` unreachable destination.
