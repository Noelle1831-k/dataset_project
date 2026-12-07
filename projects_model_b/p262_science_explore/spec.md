# Science Explore — virtual laboratory protocol (Model B)

Headless `stdin -> stdout` engine. One command per line, blank lines ignored,
`EXIT`/`QUIT`/EOF terminates with exit code 0. Every malformed input answers a
single `ERR <CODE>` line and keeps the process alive (never a crash).

## Commands

| line | effect |
| --- | --- |
| `REGISTER <sid> <domain> <instrument> <calibration>` | create session, calibration `0..10000` basis points |
| `MEASURE <sid> <value>` | append trial, value `-1000..1000`, at most `MAX_TRIALS=12` |
| `AMEND <sid> <index> <value>` | replace 1-based trial, index must exist |
| `DISCARD <sid>` | delete session from the registry |
| `ROLLBACK <n>` | restore the state before the last `n` mutations, `n>=1` |
| `SCAN <domain> <min_score> <max_score>` | filter sessions by domain and inclusive score window |
| `RANK <k>` | multi-key leaderboard, `1<=k<=20` |
| `STATS` | global statistical rollup |

`domain` is one of `physics|chemistry|biology`; `instrument` is one of
`microscope|calorimeter|telescope|reactor|sequencer`. Instrument policy:
physics -> telescope/calorimeter, chemistry -> calorimeter/reactor,
biology -> microscope/sequencer. Any other pairing is `ERR POLICY_INSTRUMENT`.

## Integer-only mathematics

* `median`: lower median of the sorted trials (index `(n-1)//2`), so even
  counts never need a rounding decision.
* `spread = max - min`, `0` for a single trial.
* `stability = 10000 - min(10000, spread * 60)`.
* `activity = min(10000, trials * 700 + density_bonus)` where density bonus is
  `1600` for a full 12-trial session and `0` otherwise.
* `score = (calibration + stability + activity) // 3` — all operands
  non-negative, floor division is exact in C, C++, JS and Python.
* `outlier(v) := abs(v - median) * 2 > spread and abs(v - median) > 40`.
* stats: `mean = sum(scores) // count`, `median` lower median of scores,
  `p90 = sorted_scores[((count - 1) * 90) // 100]`.

## Ordering

* `SCAN`: `score` desc, `median` desc, `sid` asc (lexicographic byte order).
* `RANK`: `score` desc, `calibration` desc, `sid` asc.

## Output

```
OK REGISTER <sid> domain=<d> instrument=<i>
OK MEASURE <sid> n=<count> median=<m>
OK AMEND <sid> idx=<i> value=<v> median=<m>
OK DISCARD <sid> count=<remaining>
OK ROLLBACK applied=<n> depth=<d>
SCAN <count>            (+ one "S <sid> <domain> <score> <median> <trials>" per row)
RANK <count>            (+ one "R <pos> <sid> <score> <calibration>" per row)
STATS sessions=<n> trials=<t> mean=<m> median=<m> p90=<p> outliers=<o>
DOMAIN physics=<n> chemistry=<n> biology=<n>
ALERT <sid> score=<s> class=<elite|nominal|sparse>
```

An `ALERT` line follows a `MEASURE`/`AMEND` whose recomputed score is `>= 7000` (`elite` at `>= 8000`).

## Error codes

`ERR SYNTAX`, `ERR ARG_COUNT`, `ERR BAD_ID`, `ERR BAD_DOMAIN`,
`ERR BAD_INSTRUMENT`, `ERR BAD_VALUE`, `ERR POLICY_INSTRUMENT`, `ERR RANGE`,
`ERR CAPACITY`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR EMPTY`,
`ERR UNKNOWN_CMD`.
EOF and `EXIT` always exit 0; errors never change the exit code.
