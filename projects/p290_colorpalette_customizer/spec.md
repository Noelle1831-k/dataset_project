# ColorPalette Customizer

Pure stdin/stdout palette engine. Blank lines are ignored and `QUIT` exits 0.

## Commands
- `PAL <id> <name>` create a palette. Up to 16 palettes, id `[A-Za-z0-9_]{1,16}`, name `[A-Za-z0-9_-]{1,24}`. Reply `OK PAL <id>`.
- `ADD <id> <#RRGGBB>` append a unique swatch (up to 64). Reply `OK ADD <id> <index> <hex>`.
- `ADJUST <id> <index> <satDelta> <brightDelta> <contrastDelta>` adjust a swatch using integer saturation around the channel mean, brightness scaling, then contrast around 128. Deltas are `-100..100`. Reply `OK ADJUST <id> <index> <hex>`.
- `MIX <id> <indexA> <indexB> <percent>` append the integer channel gradient of two swatches, percent `0..100`. Reply `OK MIX <id> <index> <hex>`.
- `UNDO` restore the state before the latest successful mutation. Reply `OK UNDO <totalSwatchCount>` or `ERR EMPTY`.
- `RANK <id> <k> [minLum maxLum]` rank swatches by luminance descending, then index ascending. `k` is `0..64`; reply up to k lines `RANK <rank> <index> <hex> <luminance>`, or `RANK NONE`.
- `STATS <id>` reply `STATS <count> <avgR> <avgG> <avgB> <avgLum> <unique> <brightestIndex> <brightestHex|NONE>`.

Luminance is `(299*r + 587*g + 114*b) / 1000` using truncating integer division.
Errors are one stdout line `ERR <CODE>` and processing continues: `ARGS`, `SYNTAX`, `UNKNOWN`, `EXISTS`, `NOTFOUND`, `RANGE`, `CAPACITY`, `DUP`, `EMPTY`.
