# Headline Trends (p490) — Line Protocol Spec

Deterministic stdin -> stdout trending-news engine. Blank lines ignored; `EXIT`/`QUIT`/EOF exits 0.
All arithmetic is exact integer (basis points). Invalid input prints `ERR <CODE>` and continues.

## Commands

- `REGISTER id=<hid> cat=<category> sent=<int -100..100> reads=<int0..1000000> shares=<int0..1000000>`
  Creates an article record. Duplicate id -> `ERR DUP_ID`. Bounds violation -> `ERR BAD_ARG`.
  Reply: `OK REGISTERED <hid> heat=<int>`
- `UPDATE id=<hid> [cat=<c>] [sent=<i>] [reads=<i>] [shares=<i>]`
  Mutates present fields only. Unknown id -> `ERR NOT_FOUND`. Reply: `OK UPDATED <hid> heat=<int>`
- `REMOVE id=<hid>` -> `OK REMOVED <hid>` ; unknown -> `ERR NOT_FOUND`
- `ROLLBACK n=<int 1..64>` replays the last `n` committed mutations (REGISTER/UPDATE/REMOVE) in reverse,
  dropping journal entries. `n` exceeding depth -> `ERR EMPTY_JOURNAL`. Reply `OK ROLLBACK <applied> depth=<int>`
- `FILTER [cat=<c>] [minheat=<int>] [sent=<lt|le|eq|ne|ge|gt>] [sentv=<int>] [order=<heat|reads|sent|id>] [limit=<int>]`
  Reply first line `MARK <count>` then one `ROW <hid> <cat> <sent> <reads> <shares> <heat>` per match.
- `LEADERBOARD [k=<int 1..50>] [cat=<c>]` -> `BOARD <count>` then `TOP <rank> <hid> <heat> <reads>`
- `REPORT [cat=<c>]` -> `REPORT <count> <meanHeat> <medianHeat> <p90> <outliers>`
  (heat/read sums use non-negative integer floor division only)
- `INSPECT id=<hid>` -> `INSIGHT <hid> <cat> <sent> <reads> <shares> <heat> <rank> <delta>`
  where rank is 1-based heat rank among all articles and delta is heat minus cohort mean.

## Heat formula (integer, basis points then scaled)

```
engagement = reads + 3*shares
bias       = 10000 + 50*sent          # sent in [-100,100] -> [5000,15000]
heat       = (engagement * bias) / 10000     # non-negative floor division
```

Tie-breaking: heat desc, then reads desc, then id asc (lexicographic).

## Error codes
`ERR SYNTAX` malformed line, `ERR BAD_ARG` bad/out-of-range value, `ERR NOT_FOUND`,
`ERR DUP_ID`, `ERR EMPTY_JOURNAL`, `ERR UNKNOWN_CMD`.
