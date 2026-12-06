# Data Anomaly Tracker

Deterministic stdin/stdout line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
Integers are base-10 with optional leading `-`. All arithmetic is exact integer arithmetic.

## Commands
- `SERIES <id> <window> <threshold_bp>` creates a series or updates its settings. id: 1-20 chars `[A-Za-z0-9_]`. window: 2..50, threshold_bp: 0..100000.
- `OBSERVE <series_id> <timestamp> <value>` adds/replaces a timestamped point. ts: 0..1000000000, value: -1000000..1000000. Capacity 2000 points per series and 100 series.
- `ANALYZE <series_id>` evaluates the latest `window` observations. Mean and MAD use truncation toward zero. A point is anomalous when `MAD == 0 && deviation > 0`, or `MAD > 0 && deviation * 10000 > threshold_bp * MAD`. One anomaly per point; repeated analyze returns the existing anomaly id.
- `ACK <anomaly_id>` acknowledges an anomaly once.
- `QUERY <series_id> <from_ts> <to_ts>` reports point count, min, max, truncated mean, and anomaly count in the inclusive range.
- `RANK <k>` ranks series by unacknowledged anomalies desc, total anomalies desc, score desc, id asc. `k` is 1..100.
- `STATS` reports global series/point/anomaly/unacknowledged counts and score sum.
- `DELETE <series_id>` removes a series and all of its anomalies.
- `UNDO` restores the most recent successful mutation. Up to 50 snapshots.

## Outputs
`OK SERIES <id>`; `OK OBSERVE <id> <ts>`; `ANOMALY <aid> <id> <ts> <value> <score>` or `OK ANALYZE <id> normal`;
`OK ACK <aid>`; `OK QUERY <id> n=<n> min=<min> max=<max> mean=<mean> anomalies=<n>`;
`RANK <id> <unacked> <total> <score>`; `OK STATS series=<n> points=<n> anomalies=<n> unacked=<n> score=<n>`;
`OK UNDO`; `OK RANK none`.

## Errors (stdout, exit 0)
`ERR SYNTAX`, `ERR UNKNOWN`, `ERR ARG`, `ERR NOT_FOUND`, `ERR EXISTS`, `ERR RANGE`, `ERR FULL`, `ERR STATE`.
Invalid commands must not mutate state.
