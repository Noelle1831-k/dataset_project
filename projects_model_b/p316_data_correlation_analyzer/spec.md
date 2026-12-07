# Data Correlation Analyzer — Model-B protocol specification

Headless `stdin` -> `stdout` line protocol. Every input line is one command. Blank
lines are ignored. `EXIT`, `QUIT` or EOF terminates with exit code `0`. Every
malformed or out-of-domain request answers a single `ERR <CODE>` line and keeps
the process alive with exit code `0`.

## Numeric model

All arithmetic is exact integer arithmetic. Measurements are scaled integers in
`[-1000, 1000]`. Correlation coefficients are reported in basis points of
`-1.0 .. 1.0`, i.e. `r_bp` in `[-10000, 10000]`. Division always truncates
toward zero (`trunc_div`), never toward negative infinity, so Python `//`,
C `/` and JavaScript `/` agree after an explicit sign split.

Pearson correlation over `n` paired samples with integer sums
`Sx, Sy, Sxx, Syy, Sxy`:

```
A = n*Sxx - Sx*Sx          B = n*Syy - Sy*Sy
if A <= 0 or B <= 0        ->  ERR DEGENERATE
sx = isqrt(A)              sy = isqrt(B)      (floor integer square root)
if sx == 0 or sy == 0      ->  ERR DEGENERATE
num    = n*Sxy - Sx*Sy
denom  = sx * sy
r_bp   = sign(num) * ((|num| * 10000) // denom)     clamped to +-10000
```

`isqrt` is the floor square root computed by an integer Newton loop in every
language, so results are bit-identical.

Classification of `|r_bp|`: `>= 8000` STRONG, `>= 5000` MODERATE, `>= 2000`
WEAK, otherwise NONE. Direction: `POS` / `NEG` / `ZERO`.

## Limits

`MAX_OBS = 400` registered observations, `MAX_VARS = 6` variables per
observation, `MAX_K = 10` leaderboard depth, journal depth `100`.

## Commands

| Command | Grammar | Success output |
| --- | --- | --- |
| `REGISTER` | `REGISTER id=<id> <var>=<int> ...` | `OK REGISTER id=<id> fields=<n> total=<n>` |
| `UPDATE` | `UPDATE id=<id> <var>=<int> ...` | `OK UPDATE id=<id> fields=<n> changed=<n> total=<n>` |
| `REMOVE` | `REMOVE id=<id>` | `OK REMOVE id=<id> total=<n>` |
| `CORRELATE` | `CORRELATE <var> <var>` | `OK CORRELATE a=<v> b=<v> n=<n> r_bp=<n> dir=<D> class=<C>` |
| `RANK` | `RANK [k=<1..10>]` | `OK RANK pairs=<n>` then `PAIR rank=<i> a=<v> b=<v> r_bp=<n> n=<n> class=<C>` |
| `REPORT` | `REPORT var=<var>` | `OK REPORT var=<v> n=<n> mean_mu=<n> median_mu=<n> min=<n> max=<n> spread=<n>` |
| `ROLLBACK` | `ROLLBACK [n=<1..100>]` | `OK ROLLBACK restored=<n> depth=<n>` |

Identifiers match `[A-Za-z0-9_]{1,16}`; variable names match
`[A-Za-z][A-Za-z0-9_]{0,7}`.

Every successful mutation pushes one journal frame holding the previous
registry state. `ROLLBACK` restores the newest `n` frames (clamped to the
available depth) and reports how many were restored.

## Ranking tie-break

Pairs are enumerated over the sorted variable list with `a < b`. Ordering is
by `|r_bp|` descending, then `r_bp` descending, then `a` ascending, then `b`
ascending. Pairs with fewer than two samples or degenerate variance are skipped.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP_KEY`, `ERR DUP_ID`, `ERR NO_ID`,
`ERR NO_VAR`, `ERR EMPTY`, `ERR CAP`, `ERR K_RANGE`, `ERR INSUFFICIENT`,
`ERR DEGENERATE`, `ERR NO_HISTORY`, `ERR UNKNOWN`.

## Statistics

`mean_mu` and `median_mu` are milli-unit scaled (`value * 1000`). For even
sample counts the median is `((hi + lo) * 1000) // 2` with `abs`-safe
truncation. `spread = max - min`.
