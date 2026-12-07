# GraphicOrganizer CLI Specification

## Model
The workspace holds uniquely identified rectangular graphic elements. Each element has
an id, integer position `(x, y)`, positive size `(w, h)`, a non-negative layer, and a
single-token label. Coordinates may be negative. The engine is a deterministic
stdin-to-stdout line protocol; blank lines are ignored, and `QUIT` or EOF exits 0.

## Commands
| Command | Form | Successful output |
|---|---|---|
| ADD | `ADD id x y w h layer label` | `OK ADD id` |
| UPDATE | `UPDATE id x y w h layer label` | `OK UPDATE id` |
| DELETE | `DELETE id` | `OK DELETE id` |
| UNDO | `UNDO` | `OK UNDO OP id` |
| LIST | `LIST [layer|*]` | `LIST n` then `id x y w h layer label` |
| TOP | `TOP k` | `TOP n` then `rank id area` |
| OVERLAP | `OVERLAP` | `OVERLAP pairs total max` plus best `PAIR a b area` |
| STATS | `STATS` | `STATS ...` then per-layer counts |

### Validation
- id: `[A-Za-z0-9_-]+`, length 1..24.
- x and y: -10000..10000; w and h: 1..10000; layer: 0..999.
- label: one non-space token of length 1..40.
- Integers use an optional sign followed by decimal digits.
- ADD rejects a duplicate id with `ERR EXISTS`; UPDATE and DELETE need an existing id.
- LIST filters by layer when one argument is supplied (`*` means all).
- TOP ranks by area descending, then y ascending, x ascending, id ascending. `k` must
  be positive; it is clamped to the number of elements.
- OVERLAP detects pairs whose intersection has strictly positive width and height.
  The best pair is the lexicographically smallest id pair among maximum-area ties.
- STATS reports count, total area, floor mean area, bounding box extents, and distinct
  layers. Empty state uses zeros. `LAYER layer count` rows follow in ascending order.

## Errors
All errors print one line on stdout and leave exit code 0:
`ERR COMMAND`, `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR UNDO_EMPTY`.
Domain errors do not mutate state or the undo stack.
