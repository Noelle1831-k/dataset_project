# Number Mystery -- Model-B CLI specification

The engine is a deterministic stdin/stdout number-rule puzzle. Every line is one
command; blank lines are ignored and `EXIT`/`QUIT` or EOF terminates with status 0.
Commands and parameter keys are case-insensitive; output is canonical uppercase.
Unknown commands, duplicate keys, missing parameters, malformed integers and
out-of-range values print `ERR SYNTAX`, `ERR ARG` or `ERR BOUNDS` and keep the
session alive. Mutating commands before `INIT` print `ERR STATE`.

## Commands

- `INIT level=<1..5> mode=<asc|desc>` -- reset the puzzle. The target is
  `300 + 100 * level`; the per-pass increment is `level` in the chosen direction.
  Output: `OK INIT level=<n> mode=<mode> target=<target>`.
- `ADD value=<-9999..9999>` -- append a clue with the next integer id (1-based).
  Output: `OK ADD id=<id> value=<value> count=<count>`.
- `STEP [n=<1..8>]` -- apply the rule n times to every clue (default 1).
  Output: `OK STEP n=<n> pass=<total passes> count=<count> match=<target matches> sum=<sum>`.
- `UNDO [n=<1..8>]` -- restore snapshots taken before the last n successful
  ADD/STEP operations; when fewer snapshots exist all are restored. At least one
  snapshot is required. Output: `OK UNDO n=<actual> count=<count> pass=<total passes> revision=<rev>`.
- `FILTER [min=] [max=] [parity=any|even|odd] [order=asc|desc] [top=<1..256>]`
  -- range scan, stable multi-key sort (value then id; descending value still
  uses ascending id on ties), optional top-K. Emits `ENTRY id=<id> value=<value>`
  lines followed by `OK FILTER count=<selected> sum=<selected sum> top=<k>`
  (`top=0` when not requested). An empty selection is valid.
- `REPORT [detail=0|1]` -- integer statistics over the registry. With `detail=1`
  emit `ENTRY` lines first. Summary line:
  `OK REPORT count=<n> sum=<s> min=<lo> max=<hi> mean=<m> median=<md> p25=<q1> p75=<q3> outliers=<o> match=<mt> target=<t> pass=<p> revision=<r> alert=<yes|no>`.
  Empty registries use zeros. `alert=yes` when matches are at least
  `ceil(count/2)` (and count is nonzero).
- `EXIT` (or `QUIT`) -- stop reading; no output.

## Deterministic arithmetic

All values, sums and statistics are signed 64-bit safe in this domain. `mean`,
`median` and percentile sums use explicit floor division for negative numerators.
The median is the middle value, or the floor of the average of the two middles.
`p25`/`p75` use zero-based indexes `floor((count-1)*25/100)` and
`floor((count-1)*75/100)` on the ascending values. An outlier is outside
`[p25 - 2*iqr, p75 + 2*iqr]` where `iqr = p75 - p25`. There are no floats, clocks
or random sources.
