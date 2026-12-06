# CyberDefender — Line Protocol Spec

Events: id (string, no whitespace, <=32 chars), src (attack source key), sev (1..5 int),
conf (0..100 int), count (1..9 int, repeats/observations). Unique ids.

## Commands
- `ADD id src sev conf`        -> `OK <id>` ; errors ERR SYNTAX / ERR ARG / ERR EXISTS / ERR LIMIT (max 400 events)
- `DEL id`                     -> `OK <id>` (snapshot pushed) ; ERR NOENT / ERR SYNTAX
- `UPDATE id sev conf`         -> `OK <id>` (snapshot pushed)
- `TAG id name`                -> `OK tags=<k>` adds tag (idempotent); name `[a-z][a-z0-9_]{0,15}` ; ERR ARG
- `RANK sev`                   -> `RANK <sev> <n> i:id:s` sorted risk desc, tie id asc. Prints all events with sev>=given sev (1..5).
- `SCORE id`                   -> `SCORE id <s> <lvl>` lvl = LOW|MOD|HIGH|CRIT
- `BATCH c file k`             -> apply op to telem from one source region: `c` in {rise,fall}; for each event with src==file: conf += k (rise), conf -= k (fall), clamp 0..100; one snapshot; `OK <changed>`
- `UNDO`                       -> `OK <restored>` pops snapshot (restores full state) ; ERR EMPTY
- `STATS`                      -> `STATS n=<n> avg=<x> max=<x> min=<x> src=<k>`
- `QUIT` / EOF                 -> exit 0. Blank lines ignored.

## Risk score formula
- base = 10 * sev * (1 + sev) / 2  -> severity weight: 10,30,60,100,150
- noise = (100 - conf) / 10.0 (confed % reduction)
- rep = count * 2
- score = base + rep + noise
- amplify: if src has >=3 events, score *= 1.05 (shared attack campaign)
- clamp score <= 200.0
Rendered with 2 decimals. Level: score < 40 -> LOW, < 90 -> MOD, < 140 -> HIGH else CRIT.
Event count increments +1 every successful UPDATE or BATCH touch (capped at 9).
Stats over all events: avg/max/min rendered with 2 decimals; empty -> n=0 avg=0.00 max=0.00 min=0.00 src=0.
Undo history cap 32 snapshots.

## Rounding contract
All score/average output is fixed to 2 decimals with round-half-up applied to the
exact decimal expansion of the IEEE-754 double (equivalent to Python `:.2f`,
JS `toFixed(2)`). The C port parses the first 101 decimal digits via
`snprintf("%.101f")` instead of multiplying binary doubles, so tie values such as
`22.5749999...` (produced by `x * 1.05`) print identically in every language.
