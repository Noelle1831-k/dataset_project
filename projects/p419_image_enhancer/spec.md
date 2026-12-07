# p419_image_enhancer

A deterministic stdin/stdout image-enhancement engine. Images are symbolic RGB
canvases; every operation uses exact integer arithmetic and is undoable.

## Commands

- `CREATE <id> <w> <h> <r> <g> <b>` creates a filled canvas. Dimensions are
  `1..64`, channels `0..255`, at most 64 images. `id` is 1..16 ASCII letters,
  digits, `_` or `-`, and may not be `ALL`.
- `SET <id> <x> <y> <r> <g> <b>` replaces one pixel.
- `ADJUST <id> <bright> <contrast_bp> <sat_bp>` applies brightness
  (`-255..255`), contrast around 128 (`0..20000`, neutral 10000), and
  saturation around integer luma (`0..20000`, neutral 10000).
- `FILTER <id> <invert|gray|sepia|threshold> [arg]` applies a deterministic
  color filter; `threshold` needs an argument in `0..255`.
- `TRANSFORM <id> CROP <x> <y> <w> <h>`, `TRANSFORM <id> RESIZE <nw> <nh>`,
  or `TRANSFORM <id> DELETE` edits canvas geometry or removes an image.
- `QUERY <id> STAT`, `QUERY <id> HIST`, `QUERY ALL LIST`, or
  `QUERY ALL TOP <k> <luma|contrast|color>` reports metrics.
- `UNDO <n>` reverts the last `n` successful mutations, restoring create,
  edit, transform and delete operations in LIFO order.

`QUIT` or EOF exits with status 0. Blank lines are ignored. All errors print
one `ERR <CODE>` line and the session continues. Integer division truncates
toward zero; colors clamp to `0..255`.
