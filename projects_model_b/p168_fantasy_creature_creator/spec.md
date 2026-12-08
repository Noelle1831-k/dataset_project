# p168 Fantasy Creature Creator — Model-B spec

Pure stdin -> stdout protocol. One command per line, tokens `key=value`, blank
lines ignored, `EOF`/`EXIT`/`QUIT` exit 0. All arithmetic is exact integer math
(no floats). Errors print `ERR <CODE>` and keep the process at exit code 0.

## Grammar

`<VERB> key=value ...` — keys are lowercase, values are tokens or decimal ints.
Unknown key, duplicate key, or token without `=` -> `ERR SYNTAX`.
Missing required key or non-integer value -> `ERR ARG`. Integer outside its
declared range -> `ERR RANGE`.

## Commands

- `CREATE id=<tok> name=<tok> species=<sp> head=<1..9> body=<1..9> wings=<1..9> tail=<1..9> pattern=<0..5> hue=<0..359>`
  - `ok` -> `OK CREATE id=<id> score=<score>`; duplicate -> `ERR DUP`; capacity 256 -> `ERR FULL`.
- `EVOLVE id=<tok> part=<head|body|wings|tail>` — tier +1, generation +1.
  - `ok` -> `OK EVOLVE id=<id> part=<part> tier=<tier> score=<score>`; tier 9 -> `ERR RANGE`; missing -> `ERR NOTFOUND`.
- `REMOVE id=<tok>` — `OK REMOVE id=<id>`; missing -> `ERR NOTFOUND`.
- `ROLLBACK steps=<1..64>` — undo up to `steps` recorded mutations.
  - `OK ROLLBACK undone=<n> remaining=<depth>`; empty journal -> `undone=0`.
- `FILTER [id=<tok>] [species=<sp>] [min_score=<0..1000000000>] [max_score=<...>] [sort=score|rarity|gen] [order=asc|desc] [limit=<0..100>]`
  - one `CREATURE ...` line per match plus `FILTER matched=<n>`.
- `LEADERBOARD k=<1..50>` — `RANK pos=<i> id=<id> score=<score>` lines plus `LEADERBOARD count=<n>`.
- `STATS [species=<sp>]` — single `STATS count=.. mean=.. median=.. p90=.. min=.. max=.. outliers=.. species=[a=n,b=m]` line (species list sorted by name).
- `EXIT` / `QUIT` / `EOF` — silent, exit 0.

## Model

Species table `(base_hue, favored_part)`:
dragon (0, head), sylph (120, wings), kraken (200, body), wyrm (300, tail),
sprite (90, pattern). Tiers 1..9, pattern 0..5, hue 0..359.

score = power*100 + symmetry_bp//10 + hue_bp//20 + rarity

- power = 7*head + 5*body + 6*wings + 4*tail + 2*pattern + (hue % 11) + bonus,
  bonus = 3*favored_tier (favored `pattern` uses the pattern value).
- symmetry_bp = 10000 - min(10000, 900*|head-tail| + 700*|body-wings|)
- hue_bp = 10000 - min(10000, 25*hue_distance) where the distance wraps at 360.
- rarity = 11*(head+body+wings+tail) + 7*pattern + hue%13 + 5*gen

Ordering tie-break: primary key, then name ascending, then id ascending.
Statistics use non-negative floor division. Median of an even count is the
floor average of the two middle scores; p90 index is `(n-1)*90//100`;
outliers are scores whose absolute deviation exceeds twice the mean absolute
deviation.
