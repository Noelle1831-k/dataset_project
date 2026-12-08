# Data Trend Analyzer (Model B)

## Protocol
The engine reads UTF-8 lines from stdin and writes responses to stdout.
Blank lines are ignored. Commands are case-insensitive. `EXIT` or `QUIT`
ends the session with status 0. Invalid input yields `ERR <CODE>` and the
session continues. Integers are decimal, signed only with `-`, and bounded.

## Domain
A series has an id, a label, and timestamped integer observations. Appends
must use a period strictly greater than the latest period. Values and periods
are exact integers; no floating point arithmetic is used.

## Commands
- `REGISTER <id> <label>` creates an empty series. Duplicate ids are rejected.
- `APPEND <id> <period> <value>` appends one observation.
- `REMOVE <id> [period]` removes a series, or one observation when a period
  is supplied.
- `TREND <id> [window]` reports the direction and scaled slope over the
  selected trailing window.
- `RANK <metric> [topk]` ranks series by `growth`, `volatility`, or `mean`.
- `REPORT <id>` reports count, extrema, mean, median, p25, p75 and delta.
- `ROLLBACK <steps>` discards the newest journaled mutations and replays the
  remaining operations from an empty registry.

## Canonical output
Success lines start with `OK`. Sorting is descending by metric and ascending
by id on ties. Integer division floors non-negative magnitudes and applies
the sign explicitly. `slope_bp = delta * 10000 / span`.

## Error codes
`ERR SYNTAX`, `ERR CMD`, `ERR ID`, `ERR LABEL`, `ERR ARG`, `ERR BADINT`,
`ERR DUP`, `ERR ORDER`, `ERR NOTFOUND`, `ERR EMPTY`, `ERR RANGE`.
