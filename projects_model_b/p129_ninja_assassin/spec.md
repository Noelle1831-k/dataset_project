# Ninja Assassin — deterministic mission ledger

The engine reads one command per line from stdin and writes canonical lines to stdout.
Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with status 0. Errors print
`ERR <CODE>` and never abort the session. All arithmetic is integer-only.

## Target record

Each registered target has an id, zone, threat `0..1000`, stealth `0..1000`,
bounty `1..999999`, and status (`ACTIVE`, `NEUTRALIZED`, `EVADED`).
Canonical form: `TARGET id=... zone=... threat=... stealth=... bounty=... status=...`.

## Commands

- `REGISTER id=<id> zone=<zone> threat=<n> stealth=<n> bounty=<n>`
  Creates an ACTIVE target. Duplicate ids are rejected. Output:
  `OK REGISTER id=<id> count=<total>`.
- `UPDATE id=<id> [threat=<signed delta>] [stealth=<signed delta>]
  [bounty=<signed delta>] [status=<ACTIVE|NEUTRALIZED|EVADED>]`
  Applies an atomic patch. At least one field is required and bounds must hold after
  the patch. A resulting threat `>= 800` prints `ALERT HIGH_THREAT ...`; stealth
  `>= 900` prints `ALERT GHOST_PROTOCOL ...`. The OK line comes first.
- `REMOVE id=<id>` deletes a target and prints `OK REMOVE id=<id> count=<total>`.
- `ROLLBACK steps=<n>` undoes the last `n` successful mutations (1..100), prints
  `OK ROLLBACK steps=<n> undone=<n> count=<total> journal=<depth>`.
- `FILTER [zone=] [min_threat=] [max_threat=] [status=] [sort=id|threat|stealth|bounty]
  [order=asc|desc] [limit=]` prints `FILTER count=<n>` then sorted TARGET lines.
  Non-id sorts use id ascending as the tie-break; id sorts use id as primary.
- `LEADERBOARD [metric=bounty|threat|stealth] [k=<1..20>]` prints a descending
  ranking with id ascending ties: `RANK <n> id=<id> value=<n>`.
- `REPORT` prints one metrics line containing totals, status counts, floor averages,
  lower median, p90 threat, high-threat outlier count, and top threat/bounty ids.

## Error codes

`SYNTAX`, `CMD`, `KEY`, `ARG`, `TYPE`, `RANGE`, `EXISTS`, `NOTFOUND`, `EMPTY`.
Integer decoders reject signs, leading-zero spellings, and values outside declared
bounds. Deltas require an explicit `+` or `-`.
