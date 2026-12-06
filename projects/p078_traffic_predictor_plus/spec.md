# Traffic Predictor Plus — headless line protocol

Reads one command per line from stdin, writes result lines to stdout, exits 0 on
`EOF` or `QUIT`. Blank lines are ignored. All arithmetic is exact integer
arithmetic; congestion scores are basis points in `[0, 20000]`.

## Commands

| Command | Meaning |
| --- | --- |
| `ADD <id> <from> <to> <length> <capacity>` | register a directed road segment |
| `OBS <id> <hour> <flow>` | record one flow observation for hour `0..23` |
| `INC <id> <hour> <severity>` | record an incident, severity `1..5` |
| `PRED <id> <hour>` | predict congestion score of a segment |
| `ROUTE <src> <dst> <hour>` | least-cost route using predicted scores |
| `RANK <k> <hour>` | top-k segments by predicted score |
| `STATS <hour>` | aggregate network statistics |
| `UNDO` | revert the most recent mutation |

Token `id`, `from` and `to` are 1..16 characters from `[A-Za-z0-9_]`.
`length` and `capacity` are in `1..1000000`; `flow` is in `0..100000`;
`hour` is in `0..23`.

## Prediction formula

For segment `e` at hour `h`:

```
avg    = sum(flow[h]) / count(flow[h])            # 0 when no observation
base   = min(15000, avg * 10000 / capacity)
pavg   = avg of hour h-1, or avg when absent
delta  = avg - pavg
trend  =  delta * 3000 / capacity                # sign handled explicitly
pen    = sum over incidents with ih <= h and h-ih <= 4 of max(0, sev*400 - (h-ih)*80)
score  = clamp(base + trend + pen, 0, 20000)
```

`/` is floor division on the magnitudes; negative trends negate the floored
magnitude, so Python, JS, C and C++ agree exactly.

## Outputs

```
OK ADD <id>
OK OBS <id>
OK INC <id>
PRED <id> <score>
ROUTE <cost> <hops> <node>[-<node>...]
ROUTE NOPATH
ROUTE 0 0 <src>            (src == dst)
RANK <position> <id> <score>      one line per entry, `RANK EMPTY` when no segment
STATS <segments> <observations> <incidents> <mean> <max> <median>
OK UNDO
```

Travel cost of one segment: `max(1, length * (1000 + score) / 1000)`. Routing
uses Dijkstra over `(cost, hops, node-id)` ordering: a candidate replaces the
current label only when its `(cost, hops)` pair is strictly smaller, so equal
cost paths resolve deterministically by hop count and node-id heap order.

## Errors (always exit code 0)

`ERR PARSE` unknown command, `ERR ARG` wrong token count, `ERR RANGE` numeric
domain violation, `ERR BADID` malformed identifier, `ERR DUP` duplicate
segment, `ERR NOID` unknown segment, `ERR CAP` segment table full,
`ERR STATE` undo with empty history.
