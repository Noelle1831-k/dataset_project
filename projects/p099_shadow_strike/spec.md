# Shadow Strike CLI Specification

A deterministic, line-oriented infiltration simulator. All arithmetic is exact integer arithmetic.
Every command writes one line to stdout. Invalid operations print `ERR <CODE>` and never terminate the process.

## State
The engine stores targets keyed by a case-sensitive identifier (1..24 ASCII alphanumeric or underscore bytes).
Each target has a zone, difficulty (1..100), value (0..10000), status (`active` or `down`) and attempt count.
The mission also tracks score, alert (0..1000), turn count and combo. The initial state is empty.

## Commands
- `INIT` clears targets, counters and undo history.
- `ADD <id> <zone> <difficulty> <value>` inserts a unique target.
- `UPDATE <id> <field> <value>` changes `zone`, `difficulty` or `value`.
- `REMOVE <id>` deletes an existing target.
- `STRIKE <id> <power> <stealth>` resolves an attempt. Effort is
  `power * 3 + stealth * 2 + (100 - difficulty)`. Effort of at least 240 is a hit.
  A hit awards `value * 2 + stealth * 5` score, lowers alert by `stealth * 2`,
  marks the target down and increments combo. A miss costs `power / 2` score and
  raises alert by `difficulty / 2 + 10` (capped at 1000).
- `UNDO` restores the state before the most recent ADD/UPDATE/REMOVE/STRIKE.
- `QUERY <zone> <status> <min_value>` filters targets. Use `-` as a wildcard for
  zone; status is `-`, `active` or `down`; min_value applies to value. Results are
  ordered by identifier and printed as `T <id> <zone> <difficulty> <value> <status> <attempts>`.
- `RANK <k>` prints up to `k` active targets ordered by descending
  `value * 1000 / (difficulty + 10)`, then descending value, then ascending identifier.
  Lines are `R <position> <id> <priority>`.
- `STATS` prints one line:
  `S targets=<n> active=<a> down=<d> value=<sum> score=<score> alert=<alert> avgdiff=<mean> turns=<turns> combo=<combo>`.
- `QUIT` exits with status 0. EOF also exits with status 0. Blank lines are ignored.

## Error codes
`ARGS`, `SYNTAX`, `BAD_ID`, `BAD_FIELD`, `RANGE`, `DUP_ID`, `NOT_FOUND`,
`TARGET_DOWN`, `FULL`, `NO_HISTORY`, `BAD_CMD`.
