# SafeGuard — headless protection console (Model-B cohort)

Line protocol on stdin -> stdout. One command per line, `key=value` fields,
blank lines ignored, `EXIT` / `QUIT` / EOF terminate with exit code 0.
Every rejection prints `ERR <CODE>` (never a crash) and keeps state untouched.

## Risk model (pure integer, basis points 0..10000)
```
penalty = min(4000, 260 * sev_sum)
risk    = clamp((100 - posture) * 100 + penalty, 0, 10000)
blocked = 1 when risk >= 7000 else 0
```
`sev_sum` is the sum of every accepted THREAT severity (1..5).

## Commands
| command | fields | success output |
|---|---|---|
| `ENROLL` | `id` (1..16 of `A-Za-z0-9_-`), `type` in `laptop,mobile,server`, `posture` 0..100 | `OK ENROLL id=<id> risk=<risk>` |
| `UPDATE` | `id`, `posture` 0..100 | `OK UPDATE id=<id> risk=<risk>` |
| `THREAT` | `id`, `sev` 1..5 | `OK THREAT id=<id> risk=<risk> blocked=<0\|1>` |
| `SCAN` | `id`, `depth` 1..3 | `SCAN id=<id> exposure=<e> verdict=<PASS\|REVIEW\|FAIL> coverage=<c>` |
| `RANK` | optional `k` 1..50 (default 5), `type`, `minposture` 0..100, `maxrisk` 0..10000 | `RANK <pos> id=<id> risk=<risk> threats=<t> posture=<p>` then `RANK TOTAL <matched>`; `RANK EMPTY` when nothing matches |
| `ROLLBACK` | `steps` 1..100 | `ROLLBACK steps=<n> seq=<seq>` |
| `REPORT` | none | `REPORT count=<n> blocked=<b> threats=<t>` + `REPORT mean=<m> median=<md> max=<mx> p90=<p90>`; `REPORT EMPTY` |

`SCAN`: `exposure = (risk * depth) // 3`, `coverage = clamp(100 - depth*20 - threats*5, 0, 100)`;
verdict `FAIL` if `exposure >= 5000`, `REVIEW` if `exposure >= 2000`, else `PASS`.

`RANK` order: risk desc, threats desc, then id asc; `RANK TOTAL` reports the number
of devices matching the predicates, not the truncated board size. `REPORT` median
takes the lower middle element for even counts; `p90` index is
`((n - 1) * 90) // 100` over ascending risk.

## ERR codes
`SYNTAX` malformed line / unknown command or field / missing required field /
bad token shape; `ARG` bad enum value or non-numeric value; `RANGE` numeric value
outside its bounds; `DUP` duplicate device id; `NOTFOUND` unknown device id;
`EMPTY` operation needs history or rows but none exist.

## Journal
Every accepted ENROLL / UPDATE / THREAT pushes one snapshot entry holding the
previous device state (or an absent marker). `ROLLBACK steps=n` replays the last
`n` entries in reverse, restores device state, and bumps the mutation sequence.
