# Custom Filter Creator (Model-B)

Integer-only symbolic photo-filter preset engine. stdin -> stdout, one command per line,
blank lines ignored, `EXIT`/`QUIT`/EOF end the loop with status 0. Every malformed line
yields `ERR <CODE>` and execution continues.

## Model
A filter preset holds `id`, `name`, three signed parameters `brightness`, `contrast`,
`saturation` (each -100..100) and an `effect` in {NONE, BLUR, SHARPEN}. Score is an
integer basis-point value 0..10000:

    score = clamp(5000 + 20*b + 15*c + 12*s + effectAdj, 0, 10000)
    effectAdj: NONE=0, BLUR=-400, SHARPEN=+600

## Commands
| line | effect |
|---|---|
| `CREATE id=.. [name=..]` | new preset, defaults 0/0/0/NONE |
| `SET id=.. key=.. value=..` | key in brightness|contrast|saturation|effect |
| `APPLY id=.. px=..` | integer pixel transform, px 0..255, increments applies |
| `INSPECT id=..` | full preset record + score + applies |
| `FILTER key=.. min=.. max=.. [effect=..]` | id-ascending matches |
| `RANK n=..` | score desc, id asc tie-break, top n |
| `ROLLBACK steps=..` | undo last n mutations via snapshots |
| `STATS` | count/mean/median/p95/min/max of scores |
| `REMOVE id=..` | delete preset |
| `EXIT` `QUIT` | terminate |

## Pixel transform (truncating integer division, sign handled explicitly)
    t1 = px*(100+b)/100
    t2 = 128 + (t1-128)*(100+c)/100
    t3 = 128 + (t2-128)*(100+s)/100
    t4 = 128 + (t3-128)*k/100   (k: NONE 100, BLUR 85, SHARPEN 120)
each stage clamped to 0..255.

## Error codes
`ERR UNKNOWN_CMD`, `ERR BAD_KEY`, `ERR BAD_INT`, `ERR BAD_VALUE`, `ERR RANGE`,
`ERR MISSING_ARG`, `ERR DUP_KEY`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`,
`ERR TOO_MANY_TOKENS`.

## Output shapes
    OK CREATE id=<id>
    OK SET id=<id> key=<k> value=<v>
    OK REMOVE id=<id>
    OK ROLLBACK steps=<n>
    APPLY id=<id> out=<0..255> score=<bp>
    INSPECT id=.. name=.. brightness=.. contrast=.. saturation=.. effect=.. score=.. applies=..
    FILTER count=<n>   then   MATCH id=<id> score=<bp>
    RANK count=<n>     then   RANK <idx> id=<id> score=<bp>
    STATS count=<n> mean=<i> median=<i> p95=<i> min=<i> max=<i>
