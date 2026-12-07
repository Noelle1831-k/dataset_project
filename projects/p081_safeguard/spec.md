# SafeGuard CLI Specification

The engine reads whitespace-separated commands from stdin. Blank lines are ignored.
Every command prints exactly one result line except `LIST` and `TOP`, which print zero
or more `DEV` lines followed by `END <count>`. `QUIT` or EOF exits with status 0.
IDs are 1..16 ASCII letters/digits/underscore/hyphen and must start with a letter or digit.

## State
A device has `id`, `trust` (0..1000), `risk` (0..1000), `status` (0 active, 1 quarantined),
`scans`, and `last_sev`. Status is 1 when `risk >= 700` or `trust <= 150`, otherwise 0.
At most 256 devices exist. History keeps the 64 most recent pre-mutation states.

## Commands
- `DEVICE <id> <trust>` creates a device. Output `OK DEVICE <id> <trust>`.
- `SCAN <id> <severity> <duration_ms>` where severity 1..100, duration 0..10000.
  Computes `gain = severity*2 + duration_ms/50` (integer division), `risk = min(1000, risk+gain)`,
  `trust = max(0, trust-severity/3)`, increments scans and sets last_sev.
  Output `OK SCAN <id> <trust> <risk> <status> <scans>`.
- `PATCH <id> <delta>` adjusts trust with delta -500..500, clamps to 0..1000, recomputes status.
  Output `OK PATCH <id> <trust> <risk> <status>`.
- `LIST <min_risk>` prints devices with risk >= min_risk sorted by risk descending,
  trust ascending, id ascending, each as `DEV <id> <trust> <risk> <status> <scans> <last_sev>`,
  then `END <count>`.
- `TOP <k>` prints the first k devices under the same ordering, then `END <count>`.
- `STATS` prints `STATS <n> <active> <quarantined> <scans> <risk_sum> <risk_avg>
  <trust_avg> <max_risk> <median_risk>`. Averages are floor integer division. Median is
  the lower median of risks in ascending order (index `(n-1)/2`); empty state reports zeros.
- `UNDO` restores the most recent pre-mutation state and pops it, printing
  `OK UNDO <remaining_depth>`. With no history it prints `ERR NO_UNDO`.

## Errors
`ERR SYNTAX` wrong argument count, `ERR ARG` invalid ID/integer/range,
`ERR EXISTS` duplicate ID, `ERR NOTFOUND` missing device, `ERR LIMIT` capacity,
`ERR NO_UNDO`, `ERR UNKNOWN` unknown command. Errors never terminate the session.
