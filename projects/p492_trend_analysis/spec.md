# p492 Trend Analysis — CLI Spec

Headless, deterministic `stdin -> stdout` line protocol engine tracking trending news
articles. Blank lines are ignored. `EOF` or `QUIT` terminates with exit code `0`.
Every malformed input prints exactly one `ERR <CODE>` line and the process keeps running.

## State

An article has `id` (1..16 chars of `A-Z a-z 0-9 _ -`), `topic` (1..24 printable
non-space chars), `category` (one of `politics sports entertainment technology business
health science world`), `score` (0..100000 trend points), `sentiment` (-100..100),
`views` (0..100000000).

Trend score is integer only:

```
trend = score * 4 + sentiment * 25 + views * 7
```

Ranking order: `trend` desc, then `score` desc, then `id` asc (byte-wise ASCII).

## Commands

| Command | Success output | Errors |
|---|---|---|
| `ADD <id> <topic> <cat> <score> <sent>` | `OK ADD <id> <trend>` | `ERR ARGS` / `ERR ID` / `ERR CAT` / `ERR RANGE` / `ERR EXISTS` |
| `UPD <id> <score> <sent>` | `OK UPD <id> <trend>` | `ERR ARGS` / `ERR NOTFOUND` / `ERR RANGE` |
| `VIEW <id> <delta>` | `OK VIEW <id> <views>` | `ERR ARGS` / `ERR NOTFOUND` / `ERR RANGE` |
| `DEL <id>` | `OK DEL <id>` | `ERR ARGS` / `ERR NOTFOUND` / `ERR ID` |
| `UNDO` | `OK UNDO <depth>` | `ERR ARGS` / `ERR EMPTY` |
| `TOPN <k>` | k rows `TOP <rank> <id> <trend>` then `END <n>` | `ERR ARGS` / `ERR RANGE` |
| `CAT <cat>` | `CAT <cat> <count> <sumScore> <avgScore> <maxScore> <sumSent> <avgSent>` | `ERR ARGS` / `ERR CAT` |
| `RANGE <lo> <hi>` | `RANGE <n>` then n rows `ITEM <id> <score>` then `END` | `ERR ARGS` / `ERR RANGE` |
| `STATS` | `STATS <count> <sumScore> <avgScore> <medianScore> <totalViews> <catCount>` | `ERR ARGS` |
| `QUIT` | `BYE` | `ERR ARGS` |

* `UNDO` pops the most recent successful state mutation (`ADD/UPD/VIEW/DEL`) and
  restores the previous state exactly; `depth` is the remaining history size.
* `UPD` overwrites `score` and `sentiment` only, `VIEW` adds `delta` to `views`.
* `RANGE <lo> <hi>` lists articles with `lo <= score <= hi`, ordered by `score`
  desc then `id` asc. `TOPN` uses dense ranking on `trend`, so equal-trend
  articles share a rank.
* Integer averages truncate toward zero: `avg = sum / count` (explicit sign handling).
* Median of sorted scores: middle element for odd `n`, truncated mean of the two
  middle elements for even `n`. `STATS` with no articles prints all zeros.

## Example

```
ADD a1 politics_vote politics 4200 15
OK ADD a1 17175
VIEW a1 40
OK VIEW a1 40
TOPN 1
TOP 1 a1 17455
END 1
UNDO
OK UNDO 1
STATS
STATS 1 4200 4200 4200 0 1
```
