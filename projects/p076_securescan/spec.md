# SecureScan CLI Specification

SecureScan is a deterministic, integer-only security scanning workspace. All input is read from stdin, one command per line. Blank lines are ignored. `EOF` or `QUIT` terminates with exit code 0. Invalid input always prints one `ERR <CODE>` line and the engine continues.

## State

Each asset has a positive id, a token name, kind `FILE` or `APP`, risk score `0..100`, a baseline integrity hash `0..1000000000`, aggregate finding data, and integrity drift data. Alerts are append-only until an undo restores an earlier snapshot.

## Commands

- `ADD <id> <name> <kind> <risk> <hash>` registers a clean asset. Duplicate ids are rejected. Output `OK ADD <id> <risk> <hash>`.
- `SCAN <id> <code> <severity>` records a threat of severity `1..5`; points are `severity * 10`. Severity >= 4 also creates a `THREAT` alert. Output `OK SCAN <id> <points> <totalFindings>`.
- `VERIFY <id> <hash>` compares the supplied hash with the baseline. A mismatch increments drift and creates an `INTEGRITY` alert. Output `OK VERIFY <id> SAME|CHANGED <drift>`.
- `UPDATE <id> <risk>` changes the risk score. Output `OK UPDATE <id> <oldRisk> <newRisk>`.
- `DELETE <id>` removes an asset. Output `OK DELETE <id>`.
- `UNDO` restores the state immediately before the last successful mutating command. Output `OK UNDO <TYPE> <id>`; an empty history gives `ERR EMPTY`.
- `REPORT STATS` prints one summary line.
- `REPORT TOP <k>` ranks at most k assets by descending score, then ascending id.
- `REPORT RANGE <kind> <min> <max>` lists matching assets in ascending id order.
- `REPORT ALERTS <limit>` lists at most limit alerts, newest first.

## Score and statistics

`score = risk * 10 + threatPoints + maxSeverity * 5 + drift * 20`. `threatPoints` is the sum of `severity * 10` over recorded findings. `STATS` reports `assets`, total `findings`, total `alerts`, integer `avgRisk = sumRisk / assets` (zero when empty), `maxRisk`, total `drift`, `tampered` count, and `clean` count (no findings and no integrity drift).

## Error codes

`ERR CMD` unknown command, `ERR ARG` malformed or out-of-range arguments, `ERR EXISTS` duplicate asset id, `ERR NOT_FOUND` unknown asset, `ERR EMPTY` undo history empty. Exit status remains zero.

## Determinism

No clock, randomness, locale-dependent formatting, external files, or floating-point arithmetic is used. Ranking ties always resolve by ascending asset id.
