# Photo Filter Mixer — symbolic CLI engine

Pure stdin -> stdout line protocol. Blank lines are ignored, `EOF` or `QUIT`
terminates with exit code 0. All arithmetic is exact integer arithmetic on
non-negative channel values; signed divisions truncate toward zero explicitly.

## State

- Images: up to 32, each with `w,h` in `1..32`, `w*h <= 1024`, `seed` in
  `0..2147483647`. Pixels are synthesized deterministically by an LCG:
  `state = (state * 1103515245 + 12345) & 0x7FFFFFFF`, channel value
  `(state >> 16) & 0xFF`, three channels per pixel in row-major order.
- Filters: up to 64, immutable once defined; `CHAIN f1 f2` references two
  earlier filters and applies `f1` then `f2`.
- Each image keeps a snapshot undo stack of at most 16 entries.

## Commands

```
DEF <fid> TINT <r> <g> <b>        channels add r,g,b (each -255..255)
DEF <fid> SCALE <r_bp> <g_bp> <b_bp>   per-channel multiply by basis points (0..20000)
DEF <fid> CONTRAST <bp>           128 + (v-128)*bp/10000, bp in 0..20000
DEF <fid> INVERT                  v -> 255-v
DEF <fid> GRAY                    luma = (299r+587g+114b)/1000 on all channels
DEF <fid> DUOTONE <lo> <hi>       luma mapped linearly into [lo,hi], both 0..255
DEF <fid> CHAIN <f1> <f2>         compose two existing filters
LOAD <iid> <w> <h> <seed>
APPLY <iid> <fid> <intensity_bp>  per-pixel blend with intensity 0..10000
MIX <iid> <fa> <fb> <t_bp>        blend fa output and fb output by t 0..10000
UNDO <iid>                        restore previous snapshot, bump revision
STATS <iid>                       aggregate report over luma values
TOP <iid> <k>                     k brightest pixels, k in 1..100, k <= pixel count
LIST                              list images then filters in insertion order
QUIT                              print BYE and exit
```

## Output

```
OK LOAD <iid> <w> <h> px=<n>
OK DEF <fid> <op>
OK APPLY <iid> <fid> bp=<bp> rev=<rev>
OK MIX <iid> <fa> <fb> t=<t> rev=<rev>
OK UNDO <iid> rev=<rev>
STATS <iid> pixels=<n> mean=<m> median=<d> min=<a> max=<b> clipped=<c>
TOP <iid> k=<k>
PIX <rank> <idx> <luma> <r> <g> <b>
LIST images=<ni> filters=<nf>
IMG <iid> <w> <h> rev=<rev> hist=<len>
FIL <fid> <op>
BYE
```

## Errors (exit code stays 0)

`ERR SYNTAX` unknown command / wrong arity / bad identifier / unknown op,
`ERR ARG` non-integer or out-of-range numeric argument, `ERR EXISTS` duplicate
id, `ERR NO_IMG` unknown image, `ERR NO_FILTER` unknown filter, `ERR HIST_EMPTY`
nothing to undo, `ERR HIST_FULL` undo stack at capacity (state unchanged),
`ERR RANGE` `k` exceeds pixel count, `ERR LIMIT` registry capacity reached.
