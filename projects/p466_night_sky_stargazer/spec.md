# Night Sky Stargazer — CLI Spec

Line protocol, one command per line, tokens separated by whitespace.
Blank lines are ignored. `EOF` or `QUIT` terminates with exit code 0.
Every error prints `ERR <CODE>` and processing continues.

## Star record
`id` (1..32 chars, alnum plus `_ - .`), `name` (same charset, 1..48 chars),
`mag` brightness 0..10000 (higher = brighter), `ra` 0..360000, `dec`
-90000..90000, `cons` constellation token 1..24 chars.

## Commands
- `ADD <id> <name> <mag> <ra> <dec> <cons>` -> `OK ADD <id>`
  errors: `E_ARGS`, `E_DOMAIN`, `E_DUP`
- `UPDATE <id> <mag> <ra> <dec> <cons>` -> `OK UPDATE <id>` (name fixed)
  errors: `E_ARGS`, `E_DOMAIN`, `E_MISSING`
- `DEL <id>` -> `OK DEL <id>`, errors: `E_ARGS`, `E_MISSING`
- `LIST <cons|*> <minMag> <maxMag>` -> `COUNT <n>` then
  `STAR <id> <name> <mag> <ra> <dec> <cons>` sorted by mag desc, id asc
  (inclusive magnitude range; min > max yields 0 rows)
- `RANK <k> <key>` key in `mag|ra|dec` -> `RANK <n>` then
  `RANK <pos> <id> <value>` pos starts at 1, sorted by value desc then id asc,
  k in 0..10000 (k=0 prints only `RANK 0`)
- `ZOOM <ra0> <ra1> <dec0> <dec1>` inclusive box -> `ZOOM <count> <brightest>`
  (`brightest` is `-` when empty; ra0 > ra1 yields empty box)
- `STATS <cons|*>` -> `STATS <count> <sumMag> <mean> <median> <brightest> <faintest>`
  mean = floor(sum/count); median = lower median; `-` for missing ids when count 0
- `UNDO <n>` -> `UNDO <applied> <pending>` rolls back up to n mutations
  (n clamped to pending, n must be 0..100000)

## Numeric rules
All values are integers. No floating point is used anywhere, so mean is
computed by truncating integer division on non-negative sums.

## Exit
Exit code 0 on EOF/QUIT and also after any error line.
