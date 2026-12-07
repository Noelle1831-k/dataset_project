# p424_video_stitcher — Video Stitcher CLI Spec

## Domain
A headless video editing engine that stitches clips into a single continuous timeline.
Every clip has an id, a source name, `dur` (duration in integer milliseconds), a
`tier` (0..4 quality class), a `trans` transition code and an `off` flag.

The timeline is an ordered sequence (`order`) of retained clips. Reordering a clip
changes the concatenation order; stitching cost is derived from transition overlap
between adjacent clips.

## Line protocol
`stdin` lines -> `stdout` lines. Blank lines ignored. `QUIT` (or EOF) exits 0.
Every command prints exactly one line. Unknown verbs print `ERR UNKNOWN`.

Integers are strictly validated: no `+`/`-` signs are accepted for numeric fields
(all numeric fields are non-negative), no leading garbage, no overflow beyond
2^31-1. Invalid arity prints `ERR ARGS`; invalid number prints `ERR NUM`;
missing clip prints `ERR NOTFOUND`; domain violation prints `ERR DOMAIN`.

## Commands

- `ADD <id> <src> <dur> <tier> <trans>` — create clip at the end of the timeline.
  `id` is a lowercase alphanumeric token (1..16). `src` is a token (1..16).
  `dur` 1..600000 ms. `tier` 0..4. `trans` 0..3.
  Prints `OK <id> <pos>` where pos is 0-based index. Duplicate id -> `ERR DUP`.
- `IMPORT <n> <id> <src> <dur> <tier> <trans> ...` — batch create `n` clips in
  order. Fails atomically (`ERR ARGS` or the first bad record's code) if any
  record is invalid; prints `OK <n> <totaldur>`.
- `SET <id> <field> <value>` — update `dur|tier|trans` in place (order unchanged).
  Prints `OK <id> <field> <value>`.
- `DEL <id>` — remove clip from timeline and store. Prints `OK <id>`.
- `MOVE <id> <pos>` — move clip to absolute position `pos` (0..len-1), shifting
  others. Prints `OK <id> <pos>`; out of range -> `ERR DOMAIN`.
- `QUERY <filter> <arg>` — filter over live clips in order.
  Filters: `tier <t>` (exact), `mindur <d>` (dur >= d), `maxdur <d>` (dur <= d),
  `trans <t>` (exact), `src <s>` (exact source token). Prints
  `OK <count> <sumdur> <firstid>`; `-` for firstid when count is 0.
- `RANK <k> <key>` — top-k live clips by key. Keys: `dur` (desc), `tier` (desc),
  `trans` (asc), `cost` (desc). Ties broken by ascending id (lexicographic).
  Prints `OK <k'> <id1>:<v1> ...` where `k' = min(k, live)`. `k` 0..1000.
- `STATS` — prints `OK <live> <totaldur> <mean> <p50> <overlap> <maxcostid>`.
  `mean` is integer floor of totaldur/live (0 when live=0). `p50` is the
  lower median by duration with id tie-break (0 when live=0). `overlap` is the
  total transition overlap milliseconds across adjacent pairs. `maxcostid`
  is the clip id with the largest stitch cost (`-` when live=0), ties -> smaller id.
- `UNDO` — revert the most recent mutating command (ADD/IMPORT/SET/DEL/MOVE).
  Prints `OK <undo|empty>`; empty stack -> `OK empty` (no error).
- `LIST [<from> <count>]` — list timeline slice. No args lists all.
  Prints `OK <count> <id:dur> ...` (`-` none). Out of range -> `ERR DOMAIN`.

## Derived arithmetic (integer-only, deterministic)

- `base = dur / (tier + 1)` (floor, non-negative).
- transition overlap for a pair `(a, b)` = `ov(a,b) = min(base_a, base_b) * (1 + trans_b) / 4`
  (floor). Note: uses the *following* clip's transition code.
- stitch cost of clip at position i (not last) = `base_i + ov(i, i+1)`;
  a last clip's cost = `base_i`. `maxcostid` uses these costs.
- `RANK cost` value = the same stitch cost.

## Example
```
ADD c1 srcA 1000 1 0     -> OK c1 0
ADD c2 srcB 2000 0 2     -> OK c2 1
STATS                    -> OK 2 3000 1500 1000 375 c2
```
(base c1 = 500, base c2 = 2000; ov = min(500,2000)*(1+2)/4 = 375;
cost c1 = 500 + 375 = 875; cost c2 = 2000; maxcostid = c2; overlap 375.)

## UNDO output shape
`OK undo <kind> <tag>` when a frame is reverted, `OK empty` when the stack is empty.
The stack holds at most 64 frames (oldest dropped first).

## LIST slice rules
`LIST` alone lists the whole timeline. `LIST <start> <count>` lists up to `count`
clips from `start`; `start > size` -> `ERR DOMAIN`; `count` truncated at the end.
Output is `OK <n> <id:dur> ...` with `OK 0 -` when empty.

Oracle output produced by the Python reference is authoritative for all cases.
