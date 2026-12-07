# Code Coverage Heatmap — CLI Specification

Line protocol engine over stdin/stdout. Blank lines are ignored. `QUIT` or EOF exits 0.
Coverage is measured in basis points (bp): `bp = floor(covered * 10000 / total)`, all values non-negative integers.

## Entities

A file record is `id` (ASCII token), `module` (ASCII token), `total` lines (>=1), `covered` lines (0..total).

## Commands

- `ADD <id> <module> <total> <covered>` — create file; duplicate id or `covered > total` is `ERR DOMAIN`.
  Output: `OK ADD <id> <bp>`
- `UPD <id> <covered>` — set covered lines for an existing file (0..total). Missing id is `ERR DOMAIN`.
  Output: `OK UPD <id> <bp>`
- `DEL <id>` — delete an existing file. Output: `OK DEL <id>`
- `LIST <module|*> <minbp> <maxbp>` — list files whose bp lies in `[minbp, maxbp]`, sorted by id ascending.
  Header `LIST <count>`, then `<id> <module> <total> <covered> <bp>` per file.
- `RANK <k> [module|*]` — lowest coverage first (bp ascending, id ascending tie-break), at most k rows.
  Header `RANK <count>`, then `<pos> <id> <module> <bp>` (pos starts at 1).
- `STATS [module|*]` — aggregate over the filter:
  `STATS files=<n> total=<t> covered=<c> mean_bp=<m> median_bp=<d> min_bp=<a> max_bp=<b> low=<l>`
  where `low` counts bp < 5000; mean and median floor integer division; empty filter yields zeros.
- `HEAT [module|*]` — heatmap rows sorted by id: `<id> <band> <bp>` where band is
  `X` bp=0, `L` <2500, `M` <5000, `H` <7500, `V` <10000, `F` bp=10000. Header `HEAT <count>`.
- `UNDO <n>` — roll back up to n recorded mutations (ADD/UPD/DEL), most recent first.
  Output `OK UNDO <applied>`.

## Errors

`ERR SYNTAX` unknown command or wrong arity. `ERR ARG` malformed token or out-of-range integer.
`ERR DOMAIN` semantic violation (duplicate/missing id, covered > total, minbp > maxbp).
All errors print to stdout and keep the process alive with exit code 0.
