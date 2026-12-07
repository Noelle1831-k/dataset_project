# Photo Background Changer (symbolic canvas engine)

Pure stdin -> stdout line protocol. Blank lines are ignored, `QUIT` or EOF exits 0.
Every invalid line prints `ERR <CODE>` and keeps exit code 0.

## Model
A canvas is `<id> <w> <h> <bg>` plus a boolean subject mask of `w*h` pixels.
`w` and `h` are in `1..64`, at most 32 canvases exist at once.
IDs are 1..15 chars of `[A-Za-z0-9_]`; colors are 1..8 chars of `[A-Za-z0-9]`
normalised to lower case. The subject mask starts empty and is the union of
every rectangle ever painted (refinement morphs it in place).

## Commands
| command | args | effect |
|---|---|---|
| `NEW` | `<id> <w> <h> <bg>` | create canvas, empty mask; `ERR EXISTS` if id taken |
| `SUBJECT` | `<id> <x> <y> <rw> <rh>` | union an in-bounds rectangle into the mask |
| `REFINE` | `<id> grow\|shrink <n>` | n iterations of 4-neighbour dilation / erosion |
| `APPLY` | `<id> <color>` | set replacement background, needs a non-empty mask |
| `SHOW` | `<id>` | `OK <id> <w> <h> <bg> <newbg|-> <subject> <coverage_bp> <applied>` |
| `RANK` | `<k> [min_bp]` | top-k by coverage desc, subject desc, id asc |
| `DROP` | `<id>` | delete canvas |
| `UNDO` | - | restore the state before the last mutation |
| `STATS` | - | `OK <count> <pixels> <subject> <mean_bp> <median_bp> <max_bp> <applied>` |

`RANK` prints `OK <n>` then `<pos> <id> <coverage_bp> <subject>` per entry.
`coverage_bp = subject * 10000 // (w*h)` (integer floor, non-negative only).

## Errors
`ERR SYNTAX`, `ERR ARGS`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR RANGE`,
`ERR NO_SUBJECT`, `ERR EMPTY_HISTORY`, `ERR LIMIT`.
History keeps up to 64 inverse snapshots; `UNDO` restores exactly one canvas.
