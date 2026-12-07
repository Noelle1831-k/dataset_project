# Motion Analysis Trainer (Model-B)

Deterministic stdin -> stdout kinematic review engine. One command per line, blank
lines ignored, `EXIT` or `QUIT` or EOF terminates with status 0. Every accepted
command prints one or more `OK ...` lines; every rejected command prints exactly one
`ERR <CODE>` line and processing continues.

## Domain constants

- Sports: `SPRINT`, `JUMP`, `LIFT`, `SWIM`, `SERVE`, `DUNK`
- Joints and target angles (degrees): `KNEE` 90, `ELBOW` 120, `HIP` 45,
  `ANKLE` 20, `SHOULDER` 160, `TORSO` 10
- Angles are integers in `[0, 180]`; ticks are integers in `[0, 1000000]`
- Technique accuracy per sample (basis points, integer floor):
  `d = |angle - target|`, `accuracy = 10000 - (d * 10000) // 180`
- Athlete score is the floor mean of sample accuracies: `sum(acc) // n`
- Grades: `>=9000 ELITE`, `>=8000 STRONG`, `>=6500 SOLID`, `>=5000 DEVELOPING`,
  otherwise `NEEDS_WORK`
- Flags in fixed order: `LOW_SAMPLE` when samples `< 3`, `OVEREXTEND` when any
  sample deviation `d > 45`; joined by commas, `NONE` when empty.

## Commands

| Command | Arguments | Success output |
|---|---|---|
| `REGISTER` | `<id> <sport>` | `OK REGISTER id=<id> sport=<sport>` |
| `CAPTURE` | `<id> <tick> <joint> <angle>` | `OK CAPTURE id=<id> tick=<t> joint=<j> angle=<a> accuracy=<bp>` |
| `EVAL` | `<id>` | `OK EVAL id=<id> samples=<n> score=<bp> grade=<g> flags=<f>` |
| `FILTER` | `<sport|*> <min_score>` | `OK FILTER count=<n>` then `ROW id=<id> score=<bp> grade=<g>` |
| `LEADERBOARD` | `<k>` | `OK LEADERBOARD k=<k> count=<n>` then `RANK <i> id=<id> score=<bp>` |
| `REPORT` | `<id>` | `OK REPORT id=<id> samples=<n> mean=<m> median=<md> p90=<p> min=<mn> max=<mx> spread=<sp> score=<bp> grade=<g> flags=<f>` |
| `ROLLBACK` | `<k>` | `OK ROLLBACK undone=<k> seq=<seq>` |
| `STATE` | none | `OK STATE athletes=<n> samples=<t> scored=<s> seq=<seq>` |

`FILTER` and `LEADERBOARD` sort by score descending, then id ascending.
`LEADERBOARD` considers only athletes holding at least one sample and caps `k`
at `1..100`. `REPORT` median uses the lower middle element for even counts;
`p90` index is `((n-1) * 90) // 100` over the ascending angle list.

## Rollback semantics

The journal records every mutating command (`REGISTER`, `CAPTURE`) as a normalized
line. `ROLLBACK k` drops the last `k` journal entries and replays the remaining
entries from an empty registry; `k` must satisfy `1 <= k <= journal length`.
`seq` always equals the journal length.

## Error codes

`ERR SYNTAX` (arity), `ERR UNKNOWN_CMD`, `ERR ARG` (non-integer / malformed token),
`ERR RANGE` (integer outside bounds), `ERR SPORT`, `ERR JOINT`, `ERR DUP_ID`,
`ERR NO_ATHLETE`, `ERR TICK_ORDER`, `ERR ROLLBACK_RANGE`.
