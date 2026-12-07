# Data Correlator — Model B Line Protocol

## Model

A dataset is a collection of named integer series.  Each series is registered
with a stable lower-case id, a short display name, and a group (`X`, `Y`, or
`Z`).  Samples are appended in order and paired by their zero-based positions.
At most 64 samples are kept per series; sample values are integers in
`[-1000, 1000]`.

Input is one command per line.  Blank lines are ignored.  Arguments are
whitespace-separated `key=value` tokens.  Every valid command prints a line
beginning with `OK`; invalid commands print one `ERR <CODE>` line and the
session continues.  `EOF`, `EXIT`, and `QUIT` end the session with status 0.

## Commands

- `REGISTER id=<id> name=<name> [group=X]` — create an empty series.
- `APPEND id=<id> value=<int>` — append one sample (maximum 64).
- `UPDATE id=<id> index=<int> value=<int>` — replace an existing sample.
- `REMOVE id=<id>` — delete a series.
- `ROLLBACK [steps=<int>]` — undo the last one or more mutations.
- `CORRELATE a=<id> b=<id> method=pearson|spearman` — correlate the first
  `min(len(a), len(b))` paired samples; at least 3 pairs are required.
- `RANK anchor=<id> method=pearson|spearman top=<int> [group=X]` — rank other
  eligible series by absolute coefficient, then signed coefficient, then id.
- `REPORT id=<id>` — emit integer sample statistics and quartiles.

Ids are 1–24 characters from `a-z`, `0-9`, `_`, and `-`; input ids are
lower-cased.  Names are 1–24 characters from letters, digits, `_`, `-`,
and `.`, with case preserved.  Duplicate keys and malformed tokens are errors.

## Coefficients

Coefficients are printed as signed basis points in `[-10000, 10000]`.
Pearson uses centered integer cross-products.  Spearman uses midranks and the
exact integer formula `1 - 6*sum(d^2)/(n*(n^2-1))`.  Rounding is half away from
zero.  Strength labels are exact at the boundaries: `0` is `none`,
`1..2999` is `weak`, `3000..6999` is `moderate`, and `7000..10000` is `strong`.

## Stable Output Shapes

```
OK REGISTER id=<id> n=0 rev=<rev>
OK APPEND id=<id> n=<n> sum=<sum>
OK UPDATE id=<id> index=<i> value=<v> n=<n>
OK REMOVE id=<id> rev=<rev>
OK ROLLBACK steps=<requested> applied=<count> rev=<rev>
OK CORRELATE a=<id> b=<id> method=<m> n=<n> coeff=<bp> strength=<s> direction=<d>
OK RANK anchor=<id> method=<m> count=<k>
<rank> id=<id> coeff=<bp> strength=<s>
OK REPORT id=<id> name=<name> group=<g> n=<n> sum=<sum> min=<min> max=<max> mean_bp=<bp> median_bp=<bp> p25_bp=<bp> p75_bp=<bp>
```

## Error Codes

`ERR CMD`, `ERR SYNTAX`, `ERR KEY`, `ERR VALUE`, `ERR ARG`, `ERR ID`,
`ERR NAME`, `ERR GROUP`, `ERR METHOD`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR LIMIT`, `ERR INDEX`, `ERR SAMPLE`, `ERR ZERO_VAR`, `ERR NO_HISTORY`,
`ERR TOP`, `ERR SELF`.  Errors never terminate the session.
