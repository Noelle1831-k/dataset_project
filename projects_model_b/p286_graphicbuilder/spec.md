# GraphicBuilder (Model B)

A stdin/stdout vector-layer engine. Every mutation is preceded by a journal snapshot.
Invalid input prints `ERR <CODE>` and never terminates the process.

## Commands
- `DEFINE id kind w h fill` : create a layer (`rect|ellipse|path`, dimensions 1..4096, fill 0..10000).
- `UPDATE id field value` : field is `w`, `h`, or `fill`; value follows the same bounds.
- `REMOVE id` : delete a layer.
- `ROLLBACK [n]` : undo the last n successful mutations (default 1, 1..8).
- `FILTER kind [limit]` : count and list matching layers in id order.
- `LEADERBOARD k` : top layers by area, then fill, then id.
- `REPORT` : count, total/mean/lower-median/min/max area and total fill.
- `INSPECT id` : show one canonical layer line.
- `EXIT` / `QUIT` / EOF : stop with exit code 0.

Outputs use canonical `key=value` records. Areas are exact non-negative integers.
Errors: `SYNTAX`, `UNKNOWN_CMD`, `ARG`, `NOT_FOUND`, `DUPLICATE`, `FULL`, `EMPTY`.
