# ColorPalette Customizer (Model B)

A line-oriented, deterministic HSL palette service. All values are integers; no
floating point or clock/RNG state is used. Blank lines are ignored. EOF, EXIT,
and QUIT terminate with status 0. Invalid input prints `ERR <CODE>` and the
session continues.

## Commands

- `REGISTER id=<id> hue=<0..359> sat=<0..100> light=<0..100> [contrast=<0..100>]`
  Creates a color. Contrast defaults to 50.
- `ADJUST id=<id> [hue_delta=<-359..359>] [sat_delta=<-100..100>] [light_delta=<-100..100>] [contrast_delta=<-100..100>]`
  Requires at least one delta. Hue wraps modulo 360; other channels clamp 0..100.
- `REMOVE id=<id>` Deletes an entry.
- `FILTER [min_sat=] [max_sat=] [min_light=] [max_light=] [min_contrast=] [max_contrast=] [min_hue=] [max_hue=]`
  Inclusive range filters. Output is ordered by id.
- `LEADERBOARD metric=<vibrancy|sat|light|hue|contrast> [limit=<1..20>]`
  Descending metric, ascending id tie-break. Limit defaults to 3.
- `ROLLBACK [steps=<1..1000>]` Restores prior mutation snapshots; defaults to 1.
- `REPORT` Emits count, floor mean saturation, lower median lightness, nearest-rank
  p90 vibrancy, floor mean contrast, and hue span.

Success output is canonical `key=value` text. `vibrancy = 2*sat + contrast +
(100 - abs(light - 50))`. Empty lists render as `-`. Error codes include
`SYNTAX`, `BAD_ARG`, `RANGE`, `DUPLICATE`, `NOT_FOUND`, `JOURNAL_DEPTH`,
`UNKNOWN_CMD`.
