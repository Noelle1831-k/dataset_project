# SportGame Performance Assessment

Deterministic stdin -> stdout engine. One command per line, blank lines ignored,
`QUIT` or EOF exits with code 0. Every error prints `ERR <CODE>` on stdout and
leaves state untouched (exit code stays 0).

## Session

`INIT <sport> <capacity>` resets all state: active sport token (1..16 word chars)
and capacity (1..50000) bounding both roster size and record count.

## Commands

| Command | Output |
| --- | --- |
| `INIT <sport> <capacity>` | `OK INIT <sport> <capacity>` |
| `ADD <ath_id> <name>` | `OK ADD <ath_id> <name> <sport>` |
| `RECORD <rid> <ath_id> <goals> <assists> <minutes> <shots>` | `OK RECORD <rid>` |
| `EDIT <rid> <goals> <assists> <minutes> <shots>` | `OK EDIT <rid>` |
| `DEL <rid>` | `OK DEL <rid>` |
| `UNDO` | `OK UNDO <KIND> <key>` |
| `SCORE <rid>` | `SCORE <rid> <score> <tier> <bonus> <penalty>` |
| `TOP <min_total> <k>` | `TOP <n>` then `<rank> <ath_id> <name> <total> <records>` |
| `STATS` | `STATS athletes=<a> records=<r> total=<t> mean=<m> median=<med> max=<mx> min=<mn> elite=<e>` |

Bounds: goals 0..99, assists 0..99, minutes 0..999, shots 0..99, and
`goals <= shots` (shots on target must cover goals). Record ids are positive
integers, unique. Athlete ids are word tokens, unique, sport-scoped names 1..24.

## Integer scoring (all values basis points, 0..10000)

```
bonus    = shots > 0 ? (goals * 1000) / shots : 0     (floor, non-negative)
penalty  = minutes > 90 ? min(250, (minutes - 90) * 5)
         : minutes < 30 ? min(150, (30 - minutes) * 5)
         : 0
raw      = goals * 420 + assists * 180 + shots * 45 + bonus - penalty
score    = clamp(raw, 0, 10000)
tier     = ELITE >= 6500, STRONG >= 4500, SOLID >= 3000, AVERAGE >= 1500, else POOR
```

`TOP` ranks athletes of the active sport whose summed record score is
`>= min_total`, ordered by total desc, then total goals desc, then athlete id
asc; at most `k` rows.

`STATS` aggregates score values of every record in the active sport: `mean` is
floor(total/records), `median` is the middle value (floor mean of the two
middles when even), `max`/`min` are 0 when empty, `elite` counts ELITE records.

## Errors

`NO_INIT`, `SYNTAX`, `UNKNOWN`, `ARG_COUNT`, `BAD_ARG`, `RANGE`, `DUP_ID`,
`DUP_RID`, `NO_ATHLETE`, `NO_RECORD`, `CAPACITY`, `NO_UNDO`.
