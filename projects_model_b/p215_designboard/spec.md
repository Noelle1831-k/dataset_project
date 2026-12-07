# DesignBoard (p215_designboard)

Model-B cohort implementation. Pure stdin -> stdout line protocol, integer-only
arithmetic, deterministic ordering, exit code 0 for every input (including errors).

## Canvas model

Fixed canvas 1000 x 1000. An element is
`(id, kind, x, y, w, h, style, note)` with integer geometry only:

* `kind` in `rect ellipse text icon image`
* `style` in `solid outline dashed`
* `0 <= x <= 1000`, `0 <= y <= 1000`, `1 <= w,h <= 1000`
* invariant `x + w <= 1000` and `y + h <= 1000`
* `note` is a single token of at most 40 characters, or absent
* ids are 1..16 chars of alphanumerics plus `_` and `-`

## Commands

### DEFINE
`DEFINE id=<id> kind=<kind> [x=..] [y=..] [w=..] [h=..] [style=..] [note=..]`
Defaults: `x=0 y=0 w=100 h=100 style=solid`.
Response: `OK DEFINE id=.. kind=.. x=.. y=.. w=.. h=.. style=.. total=<n>`

### UPDATE
`UPDATE id=<id> [dx=..] [dy=..] [scale=<bp>] [style=..] [note=..]`
At least one mutator is required. `dx/dy` move the element; the position is
clamped into the canvas so the element stays fully visible. `scale` is basis
points in `100..40000` (`10000` = unchanged), sizes are recomputed with floor
division and clamped to `1..1000` and to the canvas edge.
Response: `OK UPDATE id=.. x=.. y=.. w=.. h=.. style=.. rev=<rev>`

### LINK
`LINK from=<id> to=<id> [label=flow|ref|group]` (default `flow`).
Self links and exact duplicate `(from,to,label)` triples are rejected.
Response: `OK LINK from=.. to=.. label=.. edges=<n>`

### FILTER
`FILTER [kind=..] [style=..] [minw=..] [maxw=..] [zone=x0,y0,x1,y1] [sort=id|x|y|w|area] [order=asc|desc] [top=<k>]`
`zone` requires the element box to be fully inside the rectangle. Sorting is
primary-key first and then `id` ascending in both orders. `top=0` means all.
Response: `OK FILTER matched=<n> shown=<m>` followed by `ROW id=.. kind=.. x=.. y=.. w=.. h=.. style=.. area=..`

### INSPECT
`INSPECT id=<id>` prints `OK INSPECT ...` plus optional `NOTE text=..` and one
`EDGE to=.. label=..` line per outgoing link, sorted by `(to,label)`.

### ROLLBACK
`ROLLBACK n=<k>` restores the snapshot taken before each of the last `k`
mutations (clamped to history length) and rewinds the revision counter.
Response: `OK ROLLBACK undone=<k> rev=<rev> elements=<n>`

### REPORT
`OK REPORT elements=.. edges=.. rev=.. area=.. meanw=.. medianw=.. p90w=.. outliers=.. density_bp=..`
followed by `KIND kind=.. count=.. area=..` lines sorted by kind. `area` is the
sum of `w*h`, `meanw` uses floor division, `medianw` averages the two middle
widths with floor division for even counts, `p90w` is the 90th percentile width
(index `(9*n+9)//10 - 1`), `outliers` counts widths strictly above the mean and
`density_bp` is `covered_area * 10000 // 1000000`.

## Errors
All failures print a single `ERR <CODE>` line and keep state unchanged:
`SYNTAX`, `BAD_NUM`, `BAD_ARG`, `UNKNOWN_CMD`, `DUP_ID`, `DUP_EDGE`,
`NOT_FOUND`, `EMPTY`. `EXIT`, `QUIT` and EOF terminate with status 0.
