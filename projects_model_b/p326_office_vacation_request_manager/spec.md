# Office Vacation Request Manager (Model B)

## Protocol

The program reads whitespace-separated commands from standard input and writes
canonical result lines to standard output. Blank lines are ignored. `EOF`, `EXIT`,
and `QUIT` end the session with exit status `0`. Every command error prints one
`ERR <CODE>` line and leaves the state unchanged.

## Commands

- `REGISTER emp=<id> name=<text> dept=<text> balance=<0..365>`
- `REQUEST req=<id> emp=<id> start=<YYYYMMDD> days=<1..60> [reason=<text>]`
- `DECIDE req=<id> decision=<approve|reject> manager=<id> [note=<text>]`
- `CANCEL req=<id> actor=<employee-id>`
- `ROLLBACK [steps=<1..1000>]`
- `FILTER [req=<id>] [emp=<id>] [status=<pending|approved|rejected|cancelled>] [dept=<text>] [sort=<start|req|days|emp>]`
- `REPORT [mode=<summary|leaderboard>] [top=<1..20>]`
- `EXIT`

## Rules

Employee identifiers are unique. Request identifiers are unique and must name a
registered employee. A request starts as `PENDING`; active requests (`PENDING` or
`APPROVED`) for the same employee may not overlap in date range. Approval requires
at least `days` remaining balance, consumes the days, and records `used`; rejection
and cancellation of a pending request do not consume balance. Cancelling an
approved request refunds its days. Only the request owner may cancel.

Every successful mutation pushes a pre-change snapshot onto a bounded journal of
24 snapshots. `ROLLBACK steps=N` restores the state before the last N successful
mutations and prints the remaining journal size. Insufficient history is `ERR EMPTY`.

## Determinism

All arithmetic uses non-negative integers. Dates are validated civil dates from
2000 through 2099. Utilization is floor(`used * 10000 / capacity`). Filter default
ordering is start date ascending then request id ascending; `sort=days` is days
descending then request id ascending. The leaderboard orders by used descending
then employee id ascending.

## Error Codes

`ERR SYNTAX`, `ERR ARG`, `ERR DUP`, `ERR NOTFOUND`, `ERR BALANCE`, `ERR STATE`,
`ERR OVERLAP`, `ERR EMPTY`, `ERR LIMIT`, `ERR UNKNOWN`.
