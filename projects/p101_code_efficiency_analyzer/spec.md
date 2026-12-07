# Code Efficiency Analyzer

Line-protocol CLI. One command per line; blank lines ignored; `QUIT` or EOF exits 0.
All arithmetic is exact non-negative integer arithmetic (no floats).

## Record
`(id, name, n, ops, space)` where `id` is 1..16 chars of `[A-Za-z0-9_-]`, `name` is
1..20 printable ASCII chars (no spaces), `n` in `1..1000000`, `ops` and `space`
in `0..100000000`. At most 4096 live records and 4096 history entries.

## Derived integer values
```
work   = (ops * 1000) // n
spwork = (space * 1000) // n
time_pts  = 10000 - min(10000, work)
space_pts = 10000 - min(10000, spwork)
score = (time_pts * 6 + space_pts * 4) // 10        # 0..10000
grade = A if score >= 8500 else B if >= 7000 else C if >= 5000 else D if >= 2500 else E
band  = CONST  if ops <= n + 8
        LINEAR if ops <= 4 * n + 16
        NLOGN  if ops <= 64 * n + 64
        QUADRATIC if ops <= n * n
        else EXPONENTIAL
```

## Commands
- `ADD <id> <name> <n> <ops> <space>` -> `OK ADD <id> <score> <band>`
- `UPDATE <id> <field> <value>` where field is `n`, `ops` or `space`
  -> `OK UPDATE <id> <field> <value> <score>`
- `DEL <id>` -> `OK DEL <id> <live_count>`
- `UNDO` -> reverts the last add/update/delete -> `OK UNDO <kind> <id> <live_count>`
- `QUERY <field> <lo> <hi>` inclusive range over field `score|n|ops|space`,
  rows sorted by id ascending: first line `COUNT <m>`, then
  `ROW <id> <name> <n> <ops> <space> <score> <grade> <band>`
- `RANK <k> [field]` default field `score`; sort desc by field value, then asc by
  `ops`, then asc by `id`; print `RANK <m>` then `R <pos> <id> <value> <score> <grade>`
- `STATS` -> `STATS count=<c> ops_total=<t> ops_mean=<t> ops_median=<m>
  space_total=<t> score_mean=<m> score_median=<m> score_min=<m> score_max=<m>
  grade_a=<a> grade_b=<b> grade_c=<c> grade_d=<d> grade_e=<e>`
  (mean and median use floor division; median is the lower median at index (c-1)//2;
  empty store prints all zeros)

## Errors
Every error prints one `ERR <CODE>` line and exits with status 0; later lines still run.
Codes: `SYNTAX` (arity), `ARG` (bad token/number/range), `DUP` (id exists),
`NOTFOUND` (unknown id for update/delete), `STATE` (undo with empty history),
`UNKNOWN` (unknown command).
