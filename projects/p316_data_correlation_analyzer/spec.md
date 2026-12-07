# Data Correlation Analyzer (p316)

A headless, deterministic stdin -> stdout line protocol engine that maintains named
variables with sparse integer sample series and computes exact integer statistics.

## Model

A variable has a unique `name` (1..16 chars, letter/underscore first, then letters,
digits or underscore) and a `group` label of the same shape. Each variable holds at
most 50 samples; a sample is a pair `(index, value)` where `index` is in `0..999`
and `value` is an integer in `-500..500`. An index is unique per variable; `ADD`
with an existing index replaces its value.

## Commands

| Command | Meaning | Success output |
|---|---|---|
| `VAR <name> <group>` | create variable | `OK VAR <name> <group>` |
| `ADD <name> <idx> <value>` | insert/replace a sample | `OK ADD <name> <idx> <value> n=<count>` |
| `DEL <name> <idx>` | delete a sample | `OK DEL <name> <idx> n=<count>` |
| `UNDO` | roll back the last VAR/ADD/DEL | `UNDO <cmd>` |
| `LIST [group]` | list variables (optionally by group), name-sorted | `LIST <count>` + `VAR <name> <group> <n>` rows |
| `RANGE <name> <lo> <hi>` | samples with index in `[lo,hi]` | `RANGE <name> <count>` + `PT <idx> <value>` rows |
| `CORR <a> <b>` | Pearson correlation in basis points | `CORR <a> <b> <r_bp> <pairs> <dir> <strength>` |
| `RANK <k>` | top-k variables by variance numerator | `RANK <k> <count>` + `R <pos> <name> <mean_milli> <var_num>` |
| `STATS` | global counters and strongest pair | `STATS vars=<v> samples=<s> pairs=<p> best=<a>:<b>:<r>` |
| `MATRIX` | full correlation matrix, name-sorted | `MAT <name> <r_1> ... <r_v>` |
| `QUIT` | terminate (also EOF) | none, exit 0 |

All correlation values are integers in `-10000..10000` (basis points of r), computed
with integer arithmetic only: `cov = n*Sxy - Sx*Sy`, `var = n*Sxx - Sx*Sx`,
`r_bp = round_half_up(cov*10000 / isqrt(varA*varB))`. Constant series yield `0`.

`dir` is `pos`, `neg` or `zero`; `strength` from `|r_bp|`: `strong` >= 9000,
`moderate` >= 7000, `weak` >= 4000, else `none`.

`mean_milli` is `round_half_up(Sx*1000/n)` with explicit sign handling (never a
negative floor division); `var_num = n*Sxx - Sx*Sx`.

## Errors

Every invalid line prints exactly one `ERR <CODE>` line and the process continues.
Codes: `SYNTAX` (unknown command or wrong arity), `NAME`, `EXISTS`, `NOENT`,
`RANGE` (index/value bounds), `CAP` (50 samples), `FEW` (<3 paired samples), `EMPTY`
(undo with empty history). Exit code is always 0.

Blank lines and surrounding whitespace are ignored. Timeout target is 2 s per case.
