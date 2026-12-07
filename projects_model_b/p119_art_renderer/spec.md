# Art_Renderer (Model-B cohort)

Deterministic symbolic rendering engine. stdin lines -> stdout lines, exit code always 0.

## Commands

| Command | Form | Meaning |
|---|---|---|
| CREATE | `CREATE <id> <cols> <rows> <palette>` | new paint layer, intensity 500 |
| STROKE | `STROKE <id> <count> <energy>` | add brush strokes, raise intensity |
| FILTER | `FILTER <id> <kind> <amount>` | apply BLUR/SHARPEN/POSTERIZE/GRAIN/EDGE |
| REMOVE | `REMOVE <id>` | archive layer (soft delete) |
| INSPECT | `INSPECT <id>` | print layer state + score |
| RANK | `RANK <k>` | top-k LIVE layers + aggregate footer |
| ROLLBACK | `ROLLBACK <n>` | undo the last n mutating commands |
| EXIT / QUIT | `EXIT` | leave the loop, exit 0 |

IDs are 1..16 ASCII alphanumerics or `_`, normalised to lowercase. `COLS`/`ROWS` 1..4096,
`PALETTE` 0..15, `STROKE count` 1..100000, `energy`/`amount` 0..1000, `RANK k` 1..50.

## Integer arithmetic (no floats anywhere)

```
density = min(10000, (strokes * 10000) // (cols + rows))
score   = (density * 3) // 4 + (intensity * 2) // 5 + min(2000, (filter_total * 3) // 2)
```

Filter deltas (`a` = amount, all floor division, clamped to 0..1000 for intensity):

```
BLUR      intensity -= a // 4          filter_total += a // 3
SHARPEN   intensity += a // 2          filter_total += a
POSTERIZE palette = (palette + a // 50) % 16   filter_total += a // 2
GRAIN     intensity unchanged          filter_total += (a * 2) // 3
EDGE      intensity unchanged          filter_total += a + a // 4
```

## Output

`OK CREATE id=<id> seq=<n>` / `OK STROKE id=<id> strokes=<n> intensity=<n>` /
`OK FILTER id=<id> kind=<K> intensity=<n> filters=<n> score=<n>` /
`OK REMOVE id=<id> archived=<live>` /
`OK LAYER id=.. cols=.. rows=.. palette=.. strokes=.. intensity=.. filters=.. score=.. status=<LIVE|ARCHIVED>` /
`RANK <pos> id=<id> score=<n>` lines then `OK RANK count=<n> mean=<n> median=<n>` /
`OK ROLLBACK undone=<n> live=<n>`.

Failures print `ERR <CODE>` where CODE is one of `E_ARGS E_ID E_RANGE E_DUP E_NOT_FOUND
E_STATE E_EMPTY E_SYNTAX E_CMD`; the process still exits 0 and keeps reading input.

## Ranking

Only `LIVE` layers. Sort by score desc, then strokes desc, then id asc. Mean/median use
non-negative integer floor over the emitted top-k scores; even count median is `(a+b)//2`.
