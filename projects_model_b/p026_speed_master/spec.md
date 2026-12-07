# Speed Master — Model-B Specification

Deterministic, tick-free time-trial engine. Pure stdin to stdout, one command per line.
Blank lines are ignored. Commands and argument keys are case-insensitive; identifiers
are case-sensitive. Arguments are strict `key=value` pairs. `EXIT` or `QUIT` or EOF
terminates with status `0`; every invalid request prints exactly `ERR <CODE>` and
continues with status `0`.

## Domain
- Car: `car` id (1..16 chars `[A-Za-z0-9_-]`), `class` in `gt|formula|rally`,
  `power` 1..2000 bhp, `grip` 0..10000 basis points.
- Track: `track` id, `length` 100..100000 m, `corners` 1..200, `par` 1000..600000 ms.
- Lap: `time` 1000..900000 ms, `boost` 0..10 charges, `clean` 0 or 1.

## Commands
| Command | Arguments | Success output |
| --- | --- | --- |
| `REGISTER` | `car class power grip` | `OK REGISTER car=<id> class=<c>` |
| `TRACK` | `track length corners par` | `OK TRACK track=<id> par=<ms>` |
| `LAP` | `car track time boost clean` | `OK LAP car=<id> track=<id> time=<ms>` |
| `RANK` | `track k` | `RANK pos=<n> car=<id> best=<ms> laps=<n>` per entry |
| `FORM` | `car` | `FORM car=<id> score=<n> tier=<S/A/B/C> laps=<n>` |
| `ROLLBACK` | `steps` | `ROLLBACK steps=<n> cars=<n> tracks=<n> laps=<n>` |
| `REPORT` | none | `REPORT cars=<n> tracks=<n> laps=<n> clean=<n> avg=<n> median=<n> p90=<n> best=<n>` |
| `EXIT` | none | (silent, exit 0) |

`RANK` requires an existing track with at least one lap (else `ERR EMPTY`); ordering is
best time ascending then car id ascending, limited to `min(k, entries)`. `FORM`
requires an existing car. `REPORT` requires at least one lap (else `ERR EMPTY`).

## Error codes
`BAD_SYNTAX`, `BAD_ARG`, `BAD_TYPE`, `RANGE`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`.

## Deterministic arithmetic (all integer, floor division)
- `form_score = max(0, power*12 + grip//50 + clean_laps*8 - boost_total*3)`
- tier cuts: `>=20000 S`, `>=14000 A`, `>=7000 B`, else `C`.
- `avg = sum(times)//n`, `median = sorted[(n-1)//2]`, `p90 = sorted[min(n-1, (n*90)//100)]`.
- Journal keeps one snapshot per accepted mutation; `ROLLBACK steps` discards the newest
  `steps` accepted mutations. `steps` 1..100 and must not exceed the journal depth (`ERR RANGE`).
