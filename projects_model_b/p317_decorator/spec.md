# Decorator CLI — Protocol Spec (Model-B)

Deterministic symbolic layout engine for decorative motifs (patterns, borders,
frames, ornaments). Pure stdin -> stdout, one reply line per accepted command,
`ERR <CODE>` otherwise. Blank lines are ignored. `EXIT` / `QUIT` (any case)
stops the engine with exit status 0. All arithmetic is integer-only.

## State

- Motif: `id` (word, <= 24 chars), `kind` in `PATTERN|BORDER|FRAME|ORNAMENT`,
  `w`/`h` in `1..999`, `ink` in `0..999`. Area = `w * h`.
- Panel: `name`, `w`/`h` in `1..999`, a list of placements and a monotonic
  slot counter starting at 1. Slots are never reused after removal.
- Placement: `slot`, `motif`, `x`, `y` in `0..999`, `scale` in `1..400`,
  `ink` in `0..999`. Effective size = `max(1, w*scale/100)` per axis
  (non-negative floor), and it must fit fully inside the panel:
  `x + eff_w <= panel.w`, `y + eff_h <= panel.h`.
- Bounds: `MAX_MOTIFS=1000`, `MAX_PANELS=16`, `MAX_SLOTS=128` placements per
  panel, `JOURNAL_DEPTH=32` snapshots per panel, `MAX_ABS_INT=10^15`.

## Commands (exactly 7)

    DEFINE <id> <kind> <w> <h> <ink>
    FRAME <name> <w> <h>
    APPLY <name> <motif> <x> <y> <scale>
    CUSTOMIZE <name> <slot> <field> <value>       field: ink|scale|x|y|remove
    ROLLBACK <name> <steps>
    FILTER <kind|ANY> [min_ink] [max_ink]
    REPORT <name> [top_k]

`CUSTOMIZE ... remove <value>` deletes the slot (value must still be present,
`-` is conventional). `REPORT` top_k defaults to 3 and is clamped to
`1..10`. `FILTER` ink bounds default to `0..999`, must satisfy
`min <= max`.

## Replies

    OK DEFINE id=<id> kind=<kind> w=<w> h=<h> ink=<ink> area=<area>
    OK FRAME panel=<name> w=<w> h=<h> area=<area>
    OK APPLY panel=<name> slot=<n> motif=<id> x=<x> y=<y> scale=<s> eff_w=<w> eff_h=<h> cov_bps=<b>
    OK CUSTOMIZE panel=<name> slot=<n> field=<f> value=<v> eff_w=<w> eff_h=<h>
    OK CUSTOMIZE panel=<name> slot=<n> field=remove remaining=<count>
    OK ROLLBACK panel=<name> reverted=<n> depth=<d> placements=<count>
    OK FILTER kind=<k> min_ink=<lo> max_ink=<hi> count=<n>
    MOTIF id=<id> kind=<kind> w=<w> h=<h> ink=<ink> area=<area>
    OK REPORT panel=<name> w=<w> h=<h> placements=<n> area_bps=<sum>
        coverage_bps=<cov> density=<D> mean_area_bps=<m> median_area_bps=<md>
        outliers=<o> top_n=<k>
    TOP rank=<r> slot=<s> motif=<id> area_bps=<a> share_bps=<p>

Every `OK REPORT` field list is emitted on one physical line. When a panel has
no placements, `top_n=0` and no `TOP` lines follow. Empty filters emit only the
`OK FILTER` header with `count=0` (status EMPTY, exit 0).

Placement area is `w * h * scale * scale` (basis-point scaled cells).
`coverage_bps = total_area_bps / panel_area` (floor), saturated density when
`coverage_bps >= 10000`. `mean_area_bps` is floor division; the median of an
even count is `(lower + upper) // 2`; an outlier is a placement with
`area_bps > 3 * mean`. `share_bps = area_bps * 10000 / total` (floor, 0 when
total is 0). LEADERBOARD order: area desc, then slot asc.

`FILTER` order: area desc, ink desc, id asc (ASCII).

## Error codes (all keep exit status 0)

`ERR UNKNOWN_CMD`, `ERR BAD_SYNTAX`, `ERR BAD_ARG`, `ERR EXISTS`,
`ERR NO_MOTIF`, `ERR NO_PANEL`, `ERR NO_SLOT`, `ERR NO_HISTORY`, `ERR LIMIT`.
Syntax covers arity, token shape and integer formatting; `BAD_ARG` covers
semantic ranges; a failed command never mutates state.
