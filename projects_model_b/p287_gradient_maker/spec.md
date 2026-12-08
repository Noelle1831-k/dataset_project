# Gradient Maker (Model-B cohort)

A deterministic stdin -> stdout engine for symbolic gradient definitions. Every
numeric quantity is an integer: stop positions are basis points (`0..10000`),
channel values are `0..255`, opacity is `0..100`, and angles are degrees
(`0..359`). No floating point arithmetic is used anywhere.

## Commands

| Command | Form | Effect |
| --- | --- | --- |
| `DEFINE` | `DEFINE id=<id> type=<linear\|radial> angle=<0..359>` | create a gradient, opacity defaults to 100 |
| `STOP` | `STOP id=<id> at=<0..10000> color=<RRGGBB> alpha=<0..255>` | upsert a colour stop (max 16 per gradient) |
| `UPDATE` | `UPDATE id=<id> [type=] [angle=] [opacity=]` | patch attributes, at least one field |
| `REMOVE` | `REMOVE id=<id>` | delete a gradient and its stops |
| `SAMPLE` | `SAMPLE id=<id> at=<0..10000>` | integer-interpolated colour + alpha |
| `FILTER` | `FILTER [type=] [min_stops=] [max_stops=] [min_angle=] [max_angle=] [sort=id\|stops\|angle] [limit=] [mode=list\|stats]` | list matching gradients or aggregate statistics |
| `ROLLBACK` | `ROLLBACK n=<1..1000>` | restore the state before the last `n` mutations |

Blank lines are ignored. `EXIT` and `QUIT` terminate with status `0`, as does
EOF.

## Arithmetic contract

Sampling between two stops `(p0,c0)` and `(p1,c1)` at position `p` uses the
weighted numerator form

```
value = (c0 * (p1 - p) + c1 * (p - p0)) / (p1 - p0)
```

where every term is non-negative, so floor division is identical in C, C++,
JavaScript and Python. Colours are emitted as uppercase `RRGGBB`. Alpha uses the
same formula. Median and p90 rollups use non-negative floor division as well.

## Output

Success lines start with `OK <CMD>`, filtered rows use `ROW`, and every rejected
input yields exactly one `ERR <CODE>` line with process exit status `0`. The
stable codes are `BAD_CMD`, `BAD_ID`, `BAD_KEY`, `BAD_ARG`, `BAD_RANGE`,
`BAD_TYPE`, `BAD_COLOR`, `DUP_ID`, `NOT_FOUND`, `LIMIT`, `EMPTY`.

Mutation history is a stack of full registry snapshots; `ROLLBACK` clamps its
request to the available depth and reports both applied and remaining depth.
