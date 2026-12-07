# Office Event RSVP Tracker (Model B)

## Transport
The engine reads UTF-8 text from stdin, one command per line, and writes one
result per input line to stdout. Blank lines are ignored. `EXIT`, `QUIT`, or
EOF terminates with status 0. Every malformed or invalid command prints an
`ERR <CODE>` line and processing continues.

## Commands
All parameters use `key=value` form. Keys are lowercase; commands are
case-insensitive. Identifiers are 1..16 ASCII letters, digits, `_` or `-`.

- `CREATE event=<id> capacity=<n>` creates an event. `n` must be in `1..100000`.
  Confirmed (`yes`) attendance is capped at `capacity`.
- `RSVP event=<id> guest=<id> status=<yes|no|wait>` adds or changes one guest
  response. A new `yes` is rejected with `ERR FULL` when the confirmed count
  already equals capacity.
- `CANCEL event=<id> guest=<id>` removes a guest response.
- `ROLLBACK event=<id> steps=<n>` restores the preceding `n` mutations for that
  event, including creation. `n` is in `1..200`.
- `FILTER event=<id> status=<yes|no|wait>` prints matching guests in ascending
  identifier order.
- `REPORT event=<id>` prints deterministic integer statistics.
- `LEADERBOARD` prints up to three events ranked by confirmed count, then fill
  basis points, then ascending event id.

## Output
Success:
```
OK
OK event=<id>
OK count=<n>
guest=<id> status=<status>
event=<id> capacity=<n> total=<n> yes=<n> no=<n> wait=<n> fill_bp=<n> attendance_bp=<n>
rank=<n> event=<id> yes=<n> fill_bp=<n>
```
Rates are non-negative integer basis points (`n * 10000 // denominator`);
a zero denominator yields `0`. Error codes: `ERR SYNTAX`, `ERR COMMAND`,
`ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR FULL`, `ERR EMPTY`, `ERR RANGE`.
