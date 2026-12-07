# Photo Filterizer — symbolic RGB canvas CLI

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.

Pixels are integer RGB triples 0..255. `LOAD` generates a deterministic canvas from
a seed; filters blend a target colour into each channel by an intensity in
`0..100`; every filter application pushes a snapshot onto that image's undo stack.

## Commands

| command | output |
|---|---|
| `LOAD <id> <w> <h> <seed>` | `OK LOADED <id> <w> <h> <pixels>` |
| `FILTER <id> <name> <intensity>` | `OK FILTER <id> <name> <intensity> <meanlum>` |
| `UNDO <id>` | `OK UNDO <id> <remaining-history>` |
| `PREVIEW <id>` | `OK PREVIEW <id> <w> <h> <mr> <mg> <mb> <meanlum> <minlum> <maxlum> <checksum>` |
| `HIST <id> <bucket>` | `OK HIST <id> <bucket> <count> <total>` |
| `LIST [filter]` | `OK LIST <n> <id> ...` (ascending id; optional last-filter selector) |
| `RANK <k> [filter]` | `OK RANK <n> <id>:<meanlum> ...` (meanlum desc, id asc) |

Filter names: `bw`, `sepia`, `vintage`, `invert`, `artistic`.

## Determinism rules

* `w,h` in `1..64`, `seed` in `0..255`, `intensity` in `0..100`, `bucket` in `0..7`,
  `k` in `0..64`, at most 64 images, undo depth 64.
* Pixel generation for pixel index `i` (0-based) and seed `s`:
  `r=(i*37+s*11)%256`, `g=(i*53+s*17+7)%256`, `b=(i*97+s*23+13)%256`.
* Luma `L=(r*299+g*587+b*114)/1000` (integer floor, non-negative).
* Blend `out=((100-t)*c + t*target)/100`, then clamped to `0..255`.
* bw target `L`; sepia targets `(393r+769g+119b)/1000`, `(196r+687g+169b)/1000`,
  `(68r+534g+24b)/1000`; vintage targets `(85r+15g)/100+30`, `(10r+90g)/100+10`,
  `(20g+80b)/100+25`; invert target `255-c`; artistic targets
  `(b/64)*64+32`, `(r/64)*64+16`, `(g/64)*64`.
* `meanlum` is the floor of the sum of luma over all pixels divided by pixel count.
* `checksum` accumulates `(i+1)*channel_value` over every channel, modulo `1000009`.

## Errors

Every malformed line prints one `ERR <CODE>` token and keeps state; exit code stays 0.
Codes: `ERR UNKNOWN_COMMAND`, `ERR BAD_ARGS`, `ERR BAD_ID`, `ERR BAD_RANGE`,
`ERR BAD_FILTER`, `ERR DUP_IMAGE`, `ERR NO_IMAGE`, `ERR LIMIT`,
`ERR EMPTY_HISTORY`, `ERR HISTORY_FULL`.
