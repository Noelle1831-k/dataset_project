# Travel Companion — Headless Line Protocol

One command per line on stdin, one result block per line on stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every malformed request prints exactly one `ERR <CODE>` line and the
engine continues with the next line.

## Entity: leg

`<id> <name> <mode> <start> <end> <dist_hm> <cost_cents>`

* `id`   1..16 chars of `[A-Za-z0-9_-]`, unique, case sensitive
* `name` 1..24 chars, no whitespace
* `mode` one of `walk bike bus train car ferry`
* `start`,`end` minutes of day, `0..1440`, with `end > start`
* `dist_hm` hundredths of a kilometre, `1..100000`
* `cost_cents` `0..1000000`

Derived integers (floor division on non-negative operands only):

```
dur       = end - start
speed_idx = dist_hm * 6000 / dur
value     = speed_idx + dist_hm * 50 / (cost_cents + 1)
```

## Commands

| command | arguments | success output |
|---|---|---|
| `ADD` | `<id> <name> <mode> <start> <end> <dist> <cost>` | `OK ADDED <id> <count>` |
| `UPDATE` | `<id> <field> <value>` | `OK UPDATED <id> <field> <count>` |
| `DEL` | `<id>` | `OK DELETED <id> <count>` |
| `UNDO` | — | `OK UNDO <kind> <id> <count>` |
| `GET` | `<id>` | `ROUTE <id> <name> <mode> <start> <end> <dur> <dist> <cost> <value>` |
| `LIST` | `<mode|*> <max_cost|*>` | `LIST <n>` / `ITEM <id> <name> <mode> <start> <end> <dist> <cost> <value>` / `END` |
| `RANK` | `<k> <key>` where key ∈ `cost dist dur value` | `RANK <n>` / `R <pos> <id> <metric>` / `END` |
| `PLAN` | `<win_start> <win_end>` | `PLAN <value> <cost> <n> <dist>` / `P <id>` / `END` |
| `STATS` | — | `STATS ...` then `MODES ...` |

`UPDATE` fields: `name mode start end dist cost`. Field edits that would
break `end > start` are rejected with `ERR ARG` and leave state untouched.

`LIST` filters by mode (unless `*`) and by `cost <= max_cost` (unless `*`),
then orders by ascending id.

`RANK` orders by the key **descending**, ties broken by ascending id, and
emits at most `k` rows (`k` in `1..200`).

`PLAN` solves weighted interval scheduling over every leg fully contained in
`[win_start, win_end]`: non-overlapping legs (`end <= next start`) maximising
the total `value`; ties prefer lower total cost, then fewer legs, then the
lower sum of insertion sequence numbers. Rows are printed in start order.

`STATS` prints totals plus integer means, the lower median of durations, and
the best-value leg (`-` when empty). `MODES` prints counts for the six modes
in fixed order.

## Error codes

`ERR SYNTAX` unknown command or wrong arity, `ERR ARG` bad number, range,
mode, field or key, `ERR ID` bad identifier, `ERR DUP` duplicate id,
`ERR NOENT` unknown id, `ERR CAP` more than 200 legs, `ERR EMPTY` undo with
an empty history.
