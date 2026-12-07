# Texture Maker (Model B)

Pure stdin/stdout deterministic texture-grid engine. Pixel values are integers 0..255; all arithmetic is integer-first.

## Commands
- `CREATE id w h seed` (1<=w,h<=64, 0<=seed<=2147483647): build a seeded 8-bit procedural grid; duplicate id is `ERR EXISTS`.
- `BRUSH id x y radius value mode` (mode SET|ADD|SUB|MAX): circular stamp including radius boundary; returns changed count.
- `NOISE id scale intensity bias`: block-coarse signed noise in `[-intensity,intensity]` plus bias, clamped; scale 1..32, intensity 0..128, bias -64..64.
- `BLEND id source mode weight`: same-size grids; MIX uses floor((a*weight+b*(100-weight))/100), ADD, MUL=floor(a*b/255), DIFF.
- `ROLLBACK id steps`: restore the nth previous grid; history is empty -> `ERR EMPTY`, too deep -> `ERR RANGE`.
- `REPORT id`: canonical size, min, max, mean basis-points, median, P90, seam edge error, sum, checksum, history depth.
- `LEADERBOARD metric k`: metric mean|max|edge|area|checksum, descending value then ascending id, at most k rows.
- `EXIT` / `QUIT` / EOF: exit 0. Blank lines ignored. Invalid input prints `ERR <CODE>` and continues.

Hashes use a fixed uint32 mixer; checksum is `sum(value*((x+1)*(y+3)+1))`.
