# Photo Filter Mixer

A deterministic stdin/stdout engine for composing photo filters.

## Commands

- `DEFINE <filter_id> <category> <strength_bp> <r_shift> <g_shift> <b_shift>`
- `LOAD <image_id> <width> <height> <r> <g> <b>`
- `APPLY <image_id> <filter_id> <mix_bp>`
- `ADJUST <image_id> <slot> <mix_bp>`
- `INSPECT <image_id>`
- `SEARCH <category|ALL> <min_strength_bp>`
- `ROLLBACK <steps>`

`EXIT`, `QUIT`, and EOF terminate with status 0. Blank and `#` lines are ignored.

## Validation

- IDs are 1..16 characters from `[A-Za-z0-9_-]`.
- Categories are `WARM`, `COOL`, `MONO`, `VIVID`.
- Strength and mix values are inclusive integers in `0..10000`.
- Channel shifts are inclusive integers in `-255..255`; image channels are in `0..255`.
- Image width and height are inclusive integers in `1..4096`.
- Slots are one-based. A mix of `0` on ADJUST removes that layer.
- Each image holds at most 16 layers. Duplicate LOAD is rejected with `ERR EXISTS`.
- DEFINE with an existing id updates the preset.
- Malformed input prints one `ERR <CODE>` line and the process continues.

## Color model

For a layer with preset strength `s`, mix `m`, and channel shift `d`, first compute
`factor = floor(s*m/10000)`. The layer's channel contribution is
`signed_floor(d*factor/10000)`, where negative values use mathematical floor.
Contributions of all layers are summed, added to the base channel, then clamped to
`0..255`. Luma is `floor((299*r + 587*g + 114*b)/1000)`.

## Successful output

- DEFINE: `OK DEFINE <id> category=<category> strength=<s> delta=<r>,<g>,<b> updated=<0|1>`
- LOAD: `OK LOAD <id> size=<w>x<h> base=<r>,<g>,<b>`
- APPLY: `OK APPLY <image> slot=<slot> filter=<filter> mix=<m>`
- ADJUST remove: `OK ADJUST <image> slot=<slot> removed=1`
- ADJUST update: `OK ADJUST <image> slot=<slot> mix=<m>`
- INSPECT emits four lines:
  `IMAGE <id> size=<w>x<h> base=<r>,<g>,<b> layers=<n> revision=<rev>`, then
  `RESULT rgb=<r>,<g>,<b> luma=<l>`, then
  `MIX count=<n> mean=<a> median=<b> max=<c> spread=<d>`, then one
  `LAYER slot=<i> filter=<f> mix=<m> effect=<r>,<g>,<b>` per layer.
- SEARCH emits `SEARCH count=<n> mean=<a> median=<b> max=<c>`, then
  `EMPTY` when no presets match, otherwise per match:
  `FILTER id=<id> category=<c> strength=<s> delta=<r>,<g>,<b> uses=<u>`.
  Sorting is strength descending, then id ascending. `uses` counts live layers.
- ROLLBACK: `ROLLBACK undone=<n> remaining=<history_size>`

## Errors

Valid syntax with a missing entity yields `ERR NOTFOUND`. Other codes are
`ERR ARG`, `ERR CMD`, `ERR CATEGORY`, `ERR RANGE`, `ERR EXISTS`, `ERR FULL`,
`ERR SLOT`, and `ERR HISTORY`. Failures never stop the CLI and never change state.
