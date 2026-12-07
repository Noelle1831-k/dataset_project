# Photo Color Palette Generator (Model B)

Deterministic stdin -> stdout symbolic photo color engine. Commands are uppercase;
arguments are `key=value` tokens. Blank lines are ignored. Every malformed command
prints `ERR <CODE>` and the process still exits 0 at EOF, `EXIT`, or `QUIT`.

## State

A photo has a canonical id, a name, and a map of six-digit uppercase RGB colors to
positive sample counts. Hex input accepts an optional leading `#`. Luminance is
`(299*r + 587*g + 114*b) // 1000`; hue is an integer degree in `0..359`.
Mutating commands (`LOAD`, `PIXEL`) record a pre-state snapshot in the journal.
Rollback restores the most recent snapshots for the requested photo.

## Commands

* `LOAD id=<id> name=<name>` creates or resets a photo. Outputs
  `OK LOAD id=<id> name=<name>`.
* `PIXEL id=<id> hex=<#RRGGBB> count=<1..100000>` adds samples (count defaults
  to 1). Outputs `OK PIXEL id=<id> hex=#RRGGBB added=<n> total=<t> colors=<u> alert=<none|capacity>`.
* `GENERATE id=<id> top=<1..32> mode=<dominant|complementary>` prints a palette
  header and `PALETTE ...` rows. Complementary rows use the RGB complement.
* `FILTER id=<id> min_lum=<0..255> max_lum=<0..255> sort=<count|lum|hue|hex> top=<1..64>`
  prints a header and matching `COLOR ...` rows. Defaults: 0, 255, `hex`, 10.
* `INSPECT id=<id>` prints weighted totals and integer luminance statistics.
* `ROLLBACK id=<id> steps=<1..64>` restores snapshots for that photo and reports
  `applied` and `remaining` journal depth.
* `LEADERBOARD top=<1..64>` ranks active photos by unique colors, total samples,
  then id. Score is `unique*1000 + min(total, 999999)`.
* `EXIT` or `QUIT` stops successfully.

## Error codes

`SYNTAX` (bad tokens/duplicate keys), `BAD_ARG` (type/range/format), `NOT_FOUND`
(unknown photo), `EMPTY` (no colors or no journal), `LIMIT` (capacity exceeded).
Capacity: 128 photos, 128 unique colors per photo, 1024 journal entries.
