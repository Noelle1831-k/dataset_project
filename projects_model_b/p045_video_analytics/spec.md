# Video Analytics — Model-B Protocol Spec

Headless `stdin -> stdout` engine. One command per line, whitespace separated
`key=value` fields. Blank lines are ignored. `EXIT`, `QUIT` or EOF terminate
with status 0. Every invalid input prints one `ERR <CODE>` line and keeps the
process alive.

## State

A camera feed holds `cam`, `zone`, `fps` (1..120), `conf` (0..10000 basis
points), per-class aggregates (`count`, `dwell` ms, `motion`), and counters
`windows`, `rejected`, `alerts`.

## Commands

| Command | Fields | Result |
|---|---|---|
| `REGISTER` | `cam zone fps conf` | `OK REGISTER cam=.. zone=.. fps=.. conf=..` |
| `INGEST` | `cam cls conf count dwell motion` | accepted when `conf >= feed.conf` |
| `UPDATE` | `cam key value` (`fps`, `conf`, `zone`) | `OK UPDATE cam=.. key=.. value=..` |
| `REMOVE` | `cam` | `OK REMOVE cam=.. windows=.. count=..` |
| `ROLLBACK` | `n` (1..1000, <= journal length) | replays all but the last `n` records |
| `FILTER` | optional `zone cls min_dwell max_conf` | `FILTER matched=N` + `FEED ...` rows |
| `LEADERBOARD` | `metric k` + optional `zone cls` | `LEADERBOARD metric=.. ranked=N` + `RANK ...` |
| `REPORT` | `metric` + optional `cls` | one aggregate line + `OUTLIER ...` rows |

`metric` is one of `count`, `dwell`, `motion`.

## Policy thresholds

Ingest acceptance uses inclusive `>=` against the feed threshold. A rejected
window increments only `rejected`. An accepted window emits, in order,
`ALERT code=COUNT_SPIKE` when the window count is `>= 8`, then
`ALERT code=DWELL_LONG` when the window dwell is `>= 120000`.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG field=<key>`, `ERR DUP_ID cam=<id>`,
`ERR NO_ID cam=<id>`, `ERR RANGE n=<n> available=<m>`,
`ERR UNKNOWN_CMD cmd=<CMD>`. All are non-fatal, exit status stays 0.

## Determinism

Only integer arithmetic is used. Averages and percentiles floor-divide.
Ties always break on ascending `cam` id (rankings) or descending value then
ascending id (outlier rows). Journal replay rebuilds the exact same state.
