# Color Scheme Designer (CLI engine)

Line protocol on stdin -> stdout. Blank lines ignored. `QUIT` or EOF exits 0.
Every invalid input prints exactly one `ERR <CODE>` line and the process continues.

Swatches: `id` (1..16 chars of [a-z0-9_-]), `hue` 0..359, `sat` 0..1000 (per mille),
`bri` 0..1000 (per mille), `name` (1..12 chars of [a-z0-9_-]). Max 64 swatches.

## Harmony score (pure integers)
```
d = |hue - 210|; if d > 180 then d = 360 - d
score = (180 - d) * 20 + (1000 - |sat - 650|) + (1000 - |bri - 550|)
```

## Commands
| command | output |
|---|---|
| `ADD id hue sat bri name` | `OK ADD <id> <score>` |
| `SET id field value` (field: hue,sat,bri,name) | `OK SET <id> <field> <value> <score>` |
| `DEL id` | `OK DEL <id>` |
| `UNDO` | `OK UNDO <ADD\|SET\|DEL>` |
| `QUERY hueLo hueHi [minSat]` | `RESULT <n>` then `ITEM <id> <hue> <sat> <bri> <score> <name>`, id ascending |
| `RANK k` | `RESULT <m>` then `RANK <pos> <id> <score> <name>`, score desc then id asc |
| `STATS` | `STAT <key> <value>` for COUNT, AVG_SAT, AVG_BRI, MEDIAN_HUE, MIN_HUE, MAX_HUE, TOTAL_SCORE, OUTLIERS |

QUERY keeps swatches with `hueLo <= hue <= hueHi` and `sat >= minSat`.
OUTLIERS counts swatches with `|sat - AVG_SAT| > 250`. Empty store prints zeros for all STAT keys.

## Error codes
`ERR SYNTAX` (wrong arity/extra tokens), `ERR ARG` (bad integer/id/name/field),
`ERR UNKNOWN` (unknown command), `ERR NOT_FOUND`, `ERR DUP_ID`, `ERR RANGE`
(k out of 1..100, hue bounds out of range or lo > hi, sat out of range),
`ERR CAPACITY` (>64 swatches or >256 history entries), `ERR EMPTY_HISTORY`.
