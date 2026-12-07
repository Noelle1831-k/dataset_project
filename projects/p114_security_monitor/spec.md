# Security Monitor CLI

One command per stdin line. Blank lines are ignored. EOF or `QUIT` exits 0.
All numbers are non-negative decimal integers; malformed commands print one
`ERR <CODE>` line and execution continues. Tokens are whitespace separated and
identifiers are 1..32 non-whitespace characters.

## State

An event has `id, src, dst, port (0..65535), bytes (1..1000000000), action
(allow|deny)`. `EVENT` inserts an event, or replaces the fields of an existing
event while preserving its list position. Rules have `id, pattern, severity
(1..5), threshold (1..1000000000)`; pattern `*` matches every source, otherwise
it matches when it is a substring of the event source. Alerts are generated with
monotonic ids `A1`, `A2`, ... and have `event_id, rule_id, severity, bytes` and
status `pending` or `acked`.

## Commands

- `EVENT id src dst port bytes allow|deny` -> `OK EVENT id`
- `RULE id pattern severity threshold` -> `OK RULE id`
- `SCAN` -> `OK SCAN n`; creates alerts for every (event, rule) pair with
  matching source and `event.bytes >= rule.threshold` that does not already
  have an alert, scanning events then rules in insertion order.
- `ACK alert_id` -> `OK ACK alert_id`; pending alert becomes acked.
- `LIST events min max action` -> `OK EVENTS n` then `E id src dst port bytes
  action` lines, insertion order, where action is `*`, `allow`, or `deny`.
- `LIST alerts all|pending` -> `OK ALERTS n` then `A id event_id rule_id
  severity bytes status` lines.
- `RANK k` -> `OK RANK n` then `R pos src score alerts pending bytes` lines.
  For each source, `score = total_bytes / 1000 + denied_events * 20 +
  pending_alerts * 10 + sum_alert_severity * 25`. Positive score components use
  integer floor division. Sort by score descending, pending descending, source
  ascending. `n` is the smaller of `k` and number of distinct sources.
- `STATS` -> `OK STATS events=<n> rules=<n> alerts=<n> pending=<n>
  bytes=<sum> avg=<floor average> median=<lower median> deny=<n>`.
- `UNDO` -> `OK UNDO event|rule|scan|ack`; reverts the latest state mutation.
  `ERR EMPTY` when history is empty.

`EVENT` with an existing id is an update. `RULE` ids are unique. `LIST` accepts
`min <= max`; `action` must be `*`, `allow`, or `deny`. `RANK` k is 1..1000000.
Invalid argument shapes use `ERR SYNTAX`; bad values use `ERR ARG` or
`ERR RANGE`; state errors use `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR ALREADY_ACKED`, or `ERR CAPACITY`.
