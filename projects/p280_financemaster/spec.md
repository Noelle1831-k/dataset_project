# FinanceMaster — deterministic finance management CLI

All money is integer cents. All ratios are integer basis points (bp, 10000 = 1.0).
The engine reads command lines from stdin and prints one or more result lines.
Blank lines are ignored; `QUIT` or EOF ends the program with exit code 0.
An invalid command never crashes: it prints `ERR <CODE>` and processing continues.

## Grammar

| Command | Rule | Success output |
| --- | --- | --- |
| `INIT <cash> <revenue> <opex>` | all three 0..1000000000, resets state | `OK INIT <cash>` |
| `STEP <n>` | 1 <= n <= 60, state initialized, cash stays >= 0 | `OK STEP <n> <revenue> <opex> <net>` |
| `INVEST <dept> <amount>` | dept in HR/MARKETING/OPS/RND, amount >= 10000 and <= cash | `OK INVEST <dept> <level> <invested> <cash>` |
| `PRICE <bp>` | 5000 <= bp <= 15000 | `OK PRICE <bp>` |
| `UNDO` | at least one recorded action | `OK UNDO <label>` |
| `QUERY CASH` | initialized | `CASH <cash>` |
| `QUERY STATE` | initialized | `STATE <cash> <ticks> <price_bp> ACTIVE` |
| `QUERY DEPT <dept>` | valid dept | `DEPT <dept> <level> <invested>` |
| `QUERY HISTORY` | initialized | `HISTORY <depth> <last_label_or_->` |
| `QUERY NET` | initialized | `NET <total_rev> <total_opex> <net>` |
| `STATS` | initialized | 11 `KEY value` lines, see below |
| `EVAL` | initialized | `EVAL <valuation> <grade>` |
| `RANK` | initialized | 4 `RANK <pos> <dept> <level> <invested> <score>` lines |

`STEP` and `INVEST` are atomic: a rejected command leaves the state untouched.
`STEP revenue`/`opex` are totals over the whole batch; `net` is revenue minus opex.

## Domain arithmetic

- `demand_bp = 20000 - price_bp`
- `rev_factor = 10000 + 500 * marketing_level + 400 * rnd_level`
- `tick_revenue = ((base_rev * demand_bp) / 10000) * rev_factor / 10000` (floor at each step)
- `cost_factor = max(2000, 10000 - 600 * ops_level - 300 * hr_level)`
- `tick_opex = base_opex * cost_factor / 10000` (floor)
- `dept_level = min(10, dept_invested / 100000)`; level cap 10
- `dept_score = level * 100000 + min(invested / 1000, 99999)`
- `valuation = cash + net_total * 4 + sum(levels) * 250000`
- `median` = lower-middle element when the tick count is even

## STATS lines

`STATS <ticks>`, `REVENUE <total>`, `OPEX <total>`, `INVESTED <total>`,
`NET <net>`, `AVG <net/ticks>`, `MEDIAN <median net>`, `BEST <best net>`,
`WORST <worst net>`, `CASH <cash>`, `RUNWAY <ticks_of_cash_at_last_net_burn>`.
Signed division truncates toward zero; non-positive burn reports runway `9999`.
AVG is 0 when no ticks ran. BEST/WORST are 0 before the first tick.

Grades: `AAA` >= 10000000, `AA` >= 4000000, `A` >= 1000000, `BBB` >= 0,
`B` >= -5000000, otherwise `C`.

## Error codes

`ERR SYNTAX` wrong arity, `ERR ARG` bad type/name, `ERR RANGE` out-of-range number,
`ERR NO_INIT` command needs `INIT` first, `ERR NO_FUNDS` amount exceeds cash,
`ERR INSOLVENT` step would drive cash negative, `ERR NO_HISTORY` empty undo stack,
`ERR CAP` tick budget exhausted, `ERR UNKNOWN` unknown command.

Tick budget is 4000; undo depth is 64 (oldest entry dropped first).
