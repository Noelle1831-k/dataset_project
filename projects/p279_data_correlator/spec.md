# Data Correlator (p279)

Headless line-protocol correlation engine. Every value is an exact integer:
coordinates are bounded to `[-100, 100]` and correlation output is basis points
(`0..10000`) so all four language ports agree bit-for-bit.

## Datasets
A dataset is an ordered list of integer `(x, y)` points. Ids and names are
`[A-Za-z0-9_]+`, at most 24 characters. At most 128 datasets, 512 points each.

## Commands
| Command | Success | Errors |
|---|---|---|
| `CREATE <ds> <name>` | `OK <ds>` | SYNTAX, ARG, EXISTS, LIMIT |
| `ADD <ds> <x> <y>` | `OK <n>` | SYNTAX, NO_DS, ARG, FULL |
| `DEL <ds> <idx>` (1-based) | `OK <n>` | SYNTAX, NO_DS, ARG, RANGE |
| `UNDO` | `OK <KIND> <ds>` | EMPTY |
| `RANGE <ds> <lo> <hi>` (x window) | `OK count=<c> sy=<sum> idx=<1,2..>` | SYNTAX, NO_DS, ARG |
| `CORR <ds>` | `OK n=<n> pearson=<p> spearman=<s>` | SYNTAX, NO_DS, SMALL, DEGENERATE |
| `STATS <ds>` | `OK n=<n> sx=<..> sy=<..> mx=<..> my=<..> vx=<..> vy=<..>` | SYNTAX, NO_DS |
| `TOP <k>` | `OK c=<c> <ds>:<bps> ...` | SYNTAX, ARG |
| `LIST` | `OK c=<c> <ds>:<name>:<n> ...` | SYNTAX |

`QUIT` or EOF terminates with exit code 0; blank lines are ignored; every invalid
input prints one `ERR <CODE>` line and still exits 0.

## Math (all integer)
Let `n`, `Sx`, `Sy`, `Sxx`, `Syy`, `Sxy` be counts and sums.
`A = n*Sxx - Sx^2`, `B = n*Syy - Sy^2`, `D = n*Sxy - Sx*Sy`.
`pearson_bps = sign(D) * min(10000, |D|*10000 // isqrt(A*B))`.
Spearman uses doubled average ranks for ties:
`rho_bps = 10000 - 3*sum(d2^2)*10000 // (2*n*(n^2-1))`.
Means truncate toward zero, variance `vx = (n*Sxx - Sx^2) // n^2`.

`max_undo` is 256 entries; the oldest record is dropped when full.

## TOP ranking
Only datasets with `n >= 2` and non-zero variance participate. Order is
`|pearson|` descending, then dataset id ascending (byte comparison).
