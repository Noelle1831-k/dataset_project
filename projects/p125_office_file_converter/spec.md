# p125_office_file_converter — Line Protocol Spec

Headless conversion-job engine. Reads stdin, writes stdout. Blank lines are ignored.
`QUIT` or EOF exits with status 0. Every invalid input prints `ERR <CODE>` on stdout
and keeps the process alive with exit code 0.

## Job fields
`id` (lowercase a-z, 0-9, `_`, `-`; 1..24 chars, unique), `src` format, `dst` format,
`bytes` (1..1000000000), `pages` (1..10000), `priority` (0..100), `status`
(`PENDING`|`DONE`), `cost_ms`, `quality` (0..100).

Formats: `DOCX PDF XLSX CSV PPTX PNG JPG TXT`.

## Allowed conversions (matrix)
```
DOCX -> PDF TXT PNG
XLSX -> CSV PDF
CSV  -> XLSX PDF
PPTX -> PDF PNG
PNG  -> JPG PDF
JPG  -> PNG PDF
PDF  -> DOCX TXT PNG JPG
```
Same source/target => `ERR SAME`; any other pair => `ERR UNSUPPORTED`.

## Cost model (exact integers, milliseconds)
`cost = BASE[src,dst] + bytes // 4096 + pages * 7`
```
DOCX->PDF 40  DOCX->TXT 22  DOCX->PNG 70
XLSX->CSV 18  XLSX->PDF 44
CSV->XLSX 26   CSV->PDF  34
PPTX->PDF 52  PPTX->PNG 78
PNG->JPG  30   PNG->PDF  48
JPG->PNG  32   JPG->PDF  50
PDF->DOCX 60  PDF->TXT  28  PDF->PNG 66  PDF->JPG 62
```
Quality: `q = 100 - LOSS[dst] - (4 if bytes > 5000000 else 0)`, `LOSS = {JPG:12,
PNG:6, TXT:5, CSV:3}`, default loss 2, clamped at 0.

## Commands
| Command | Success output |
|---|---|
| `ADD id src dst bytes pages` | `OK ADD <id> PENDING` |
| `SET id priority` | `OK SET <id> <priority>` |
| `RUN id` | `OK RUN <id> <cost_ms> <quality>` |
| `DEL id` | `OK DEL <id>` |
| `UNDO` | `OK UNDO <CMD> <id>` |
| `LIST <fmt|ALL>` | `LIST <count>` then `JOB <id> <src> <dst> <status> <priority> <bytes>` |
| `RANK <k>` | `RANK <n>` then `R <rank> <id> <priority> <bytes>` |
| `STATS` | five aggregate lines (see below) |

`LIST` is ordered by id ascending. `RANK` considers only `PENDING` jobs and orders by
priority descending, then bytes ascending, then id ascending; `k` is 1..50.

`STATS`:
```
STATS jobs=<t> pending=<p> done=<d>
BYTES total=<sum> mean=<sum//t or 0>
COST total=<done sum> mean=<done sum//d or 0>
QUALITY mean=<done sum//d or 0> median=<integer median of done quality>
OUTLIERS <count of done jobs with cost_ms > 2*COST mean>
```

## Error codes
`SYNTAX` unknown command or wrong token count, `ARG` non-integer argument,
`RANGE` integer outside its domain, `ID` malformed identifier, `DUP` duplicate id,
`MISSING` unknown id, `FORMAT` unknown format, `SAME` identity conversion,
`UNSUPPORTED` pair outside the matrix, `STATE` illegal state transition (RUN on DONE),
`EMPTY` undo with empty history.

## Undo
Every successful `ADD`, `SET`, `RUN`, `DEL` pushes one inverse record. `UNDO` pops the
most recent record and restores the exact prior job snapshot (or removes the job if it
did not exist). Undo output names the reverted command and its id.
