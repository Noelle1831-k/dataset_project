# Color Palette Picker — Model B CLI

Deterministic stdin/stdout palette studio distilled from photo color extraction.
Projects hold up to 64 weighted swatches; every mutation is journaled.

## Grammar

- `CREATE <project>` — project id: 1..16 letters, digits, `_` or `-`.
- `ADD <project> <RRGGBB> <weight>` — weight 1..1000; duplicate hex rejected.
- `UPDATE <project> <RRGGBB> <weight>` — replaces the swatch weight.
- `REMOVE <project> <RRGGBB>` — deletes one swatch.
- `FILTER <project> <min_weight> <bucket>` — bucket is `*` or integer 0..15.
- `PALETTE <project> <k>` — top k (1..8), plus METRICS rollup.
- `ROLLBACK <project> <steps>` — restores the state before the last N mutations.
- `EXIT` or `QUIT` — ends the session; EOF also exits with status 0.

All failures print exactly `ERR <CODE>` and keep the session alive:
`SYNTAX`, `UNKNOWN`, `BAD_ID`, `BAD_HEX`, `BAD_WEIGHT`, `BAD_BUCKET`,
`BAD_ARG`, `NOT_FOUND`, `EXISTS`, `CAPACITY`.

## Determinism

Channel luminance is `(r*299 + g*587 + b*114) / 1000` with floor division.
The 16-hue bucket is `(r*3 + g*5 + b*7) % 16`; complements are `255-channel`.
Swatches sort by weight descending, luminance descending, then hex ascending.
`METRICS` reports count, total weight, floor mean luminance, lower median
luminance, and the dominant bucket (ties choose the lower bucket).
