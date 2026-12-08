# Image Enhancer (Model-B)

Pure stdin/stdout deterministic grayscale image engine. Blank lines are ignored;
unknown commands or malformed arguments print one `ERR <CODE>` line and processing
continues. `EXIT`, `QUIT`, or EOF terminates with status 0.

## Commands

- `CREATE <id> <w> <h> <seed>` — build a grayscale canvas. `1..64` dimensions,
  seed `0..64`; duplicate ids are rejected.
- `APPLY <id> adjust <brightness> <contrast>` — values `-100..100`, clamped pixels.
- `APPLY <id> filter <name>` — `invert`, `solarize`, `posterize`, or `threshold`.
- `APPLY <id> crop <x> <y> <w> <h>` — in-bounds crop, dimensions `1..64`.
- `APPLY <id> resize <w> <h>` — nearest-neighbour resample.
- `INSPECT <id>` — min/max/mean/lower-median/p90/checksum and eight histogram bins.
- `RANK <metric> <order> <top> [<minw> <maxw>]` — metric in `mean`, `min`, `max`,
  `checksum`; order `asc|desc`; width filter inclusive. Ties sort by id ascending.
- `ROLLBACK <id> <steps>` — undo 1..64 recorded mutations.
- `EXIT` or `QUIT`.

## Response tokens

Success lines begin `OK`. `ROW <rank> <id> <value>` follows `OK RANK`.
Errors are exactly `ERR SYNTAX`, `ERR BAD_ARG`, `ERR NOT_FOUND`, `ERR EXISTS`,
`ERR EMPTY`, or `ERR HISTORY`. Integer arithmetic only; no floating point is used.
