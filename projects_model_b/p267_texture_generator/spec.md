# Texture Generator — CLI Engine Specification (Model-B)

Pure `stdin -> stdout` line protocol. Every request line is `COMMAND key=value ...`.
Blank lines are ignored. `EXIT`, `QUIT` or EOF terminate with exit code `0`.
Every malformed or rejected request prints exactly `ERR <CODE>` and the session continues.
Error codes: `SYNTAX`, `ARG`, `BOUNDS`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`, `ROLLBACK`.
Success lines always begin with a domain word (`OK`, `REPORT`, `FILTER`, `LEADERBOARD`) —
never with `ERR`.

## Token grammar

Tokens are separated by ASCII whitespace. Every argument token is `key=value` with a
non-empty key and a non-empty value; no token may contain a second `=`.
Keys are lowercase ASCII; values are lowercase ASCII words or strict base-10 integers.
Integers are optional `-` followed by 1..12 digits (no `+`, no leading `0` stripping needed,
no floats). Unknown key for the command, repeated key, wrong arity -> `ERR SYNTAX`.
Non-numeric text in an integer slot -> `ERR ARG`. Out-of-range integer -> `ERR BOUNDS`.
Identifiers (`id`) are 1..24 chars over `[a-z0-9_]`, first char `a`..`z`; otherwise `ERR ARG`.

Numeric bounds: `seed 0..65535`, `scale 1..64`, `octaves 1..8`, `contrast 0..100`,
`min_contrast 0..100`, `max_contrast 0..100`, `limit 1..500`, `top 1..50`, `steps 1..50`.

## Commands

### DEFINE
`DEFINE id=<ident> [seed=..] [scale=..] [octaves=..] [contrast=..] [blend=MODE] [tiling=MODE]`
Defaults: `seed=0 scale=4 octaves=3 contrast=50 blend=NORMAL tiling=CLAMP`.
`blend` in `NORMAL|ADD|MULTIPLY|OVERLAY` (case-insensitive, echoed uppercase).
`tiling` in `CLAMP|SEAMLESS`. Missing `id` -> `ERR SYNTAX`; bad id -> `ERR ARG`;
existing id -> `ERR DUPLICATE`.
Output: `OK DEFINE id=<id>`

### UPDATE
`UPDATE id=<ident> [seed|scale|octaves|contrast|blend|tiling]=...`
At least one mutable field is required besides `id`, else `ERR ARG`.
Unknown id -> `ERR NOT_FOUND`. Validation order: id syntax, field values, existence.
Output: `OK UPDATE id=<id>`

### REMOVE
`REMOVE id=<ident>` -> `OK REMOVE id=<id>`; unknown id -> `ERR NOT_FOUND`.

### FILTER
`FILTER [blend=MODE] [tiling=MODE] [min_contrast=..] [max_contrast=..] [sort=KEY] [order=asc|desc] [limit=..]`
`sort` in `id|contrast|scale|seed|octaves` (default `id`), `order` default `asc`,
`limit` default unlimited (0 emitted when absent). `min_contrast > max_contrast` -> `ERR ARG`.
Selection: `blend ==` (when given), `tiling ==` (when given), `contrast >= min`,
`contrast <= max`. Sorting: primary key (numeric keys compared as integers), ties and the
`id` key break by ascending identifier (byte-wise `strcmp` order); `desc` reverses only the
primary comparison, tie-break stays ascending. `limit` truncates after sorting.
Empty result is not an error.
```
FILTER count=<n>
ITEM id=<id> blend=<MODE> tiling=<MODE> scale=<n> octaves=<n> contrast=<n> seed=<n>
```

### LEADERBOARD
`LEADERBOARD key=contrast|scale|octaves|seed [top=..]` (default `top=3`).
Order: value descending, then id ascending. Empty registry -> `ERR EMPTY`.
```
LEADERBOARD key=<key> top=<n>
RANK pos=<1-based> id=<id> value=<n>
```

### REPORT
`REPORT id=<ident>` or `REPORT mode=ALL`. Both or neither -> `ERR ARG`.
Unknown id -> `ERR NOT_FOUND`. `ALL` on an empty registry -> `ERR EMPTY`.
```
REPORT id=<id> blend=<MODE> tiling=<MODE>
METRICS mean=<n> median=<n> min=<n> max=<n> spread=<n> energy=<n> coverage_bp=<n> unique=<n> checksum=<n>
HISTOGRAM b0=<bp> b1=<bp> b2=<bp> b3=<bp> b4=<bp> b5=<bp> b6=<bp> b7=<bp>
```
```
REPORT ALL count=<n>
STATS avg_contrast=<n> avg_scale=<n> avg_octaves=<n> seam_bp=<n> checksum=<n>
```

### ROLLBACK
`ROLLBACK steps=<n>` restores the registry snapshot taken before the `steps`-th most recent
mutation (the mutations themselves are discarded from the journal, so redos are impossible).
`steps` greater than journal depth -> `ERR ROLLBACK`.
Output: `OK ROLLBACK steps=<n> restored=<count-after-restore>`

## Deterministic pixel model (must match bit-for-bit in all four languages)

```
N     = 32                       # samples per texture profile
MOD   = 2147483647              # 2^31-1

hash(a,b,c):
  x = (a * 1103515245 + b * 12345 + c * 7919)  % MOD
  x = (x * 48271 + 12345)                      % MOD
  x = (x * 16807 + 7)                          % MOD
  return x

raw(i):
  base  = hash(seed, i, scale)
  grain = hash(seed + 31, i, octaves)
  v     = base % 256
  v     = v + ((grain % 128) * octaves) // 8        # non-negative floor division
  delta = v - 128
  delta = (delta * contrast) // 100                 # only when delta >= 0
  delta = -(((-delta) * contrast) // 100)           # only when delta < 0
  v     = 128 + delta
  return clamp(v, 0, 255)

pixels:
  p[i] = raw(i) for i in 0..N-1
  if tiling == SEAMLESS: p[i] = (raw(i) + raw((i+1) % N)) // 2
```

`//` is floor division on non-negative operands (Python `//`, C/C++ `/` on non-negative
`long long`, JS `Math.floor(a / b)`); the negative contrast delta is always handled with an
explicit absolute value so no signed truncation difference can appear.

Derived metrics (`total = sum(p)`, `s = sorted(p)`):
`mean = total // 32`, `median = s[15]`, `min = s[0]`, `max = s[31]`,
`spread = max - min`, `energy = sum(p*p) // 32`,
`coverage_bp = (count of p >= 128) * 10000 // 32`, `unique = number of distinct values`,
`checksum = sum(p[i] * (i+1)) % 1000000`.
Histogram bin of a pixel `p` is `bin = p * 8 // 256` (range 0..7); `b<k> = count(bin k) * 10000 // 32`.

`REPORT ALL`: `avg_contrast = sum(contrast) // n`, `avg_scale = sum(scale) // n`,
`avg_octaves = sum(octaves) // n`, `seam_bp = count(SEAMLESS) * 10000 // n`,
`checksum = sum(per-texture checksum) % 1000000`.

## Journal
Every successful `DEFINE`, `UPDATE`, `REMOVE` first pushes a snapshot of the whole registry
(entities in insertion order). `ROLLBACK` pops `steps` snapshots and restores the registry
to the snapshot stored with the oldest popped entry.
