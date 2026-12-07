# ThreatBlocker — CLI Spec

Line protocol on stdin, one response line per command. EOF or `QUIT` exits 0.
Blank lines are ignored.

## State
Rule: id (int >= 1), name (no spaces), severity (1..100), category (1..5),
hits (int >= 0), enabled (0/1). Store holds at most 64 rules.

## Commands
- `ADDRULE <id> <name> <sev> <cat> <hits>` -> `OK ADD <id>`; error `ERR DUP_ID`,
  `ERR BAD_ID`, `ERR BAD_NAME`, `ERR BAD_SEV`, `ERR BAD_CAT`, `ERR BAD_HITS`, `ERR FULL`
- `UPD <id> <sev> <cat> <hits>` -> `OK UPD <id>`; `ERR NO_ID`, `ERR BAD_SEV`, `ERR BAD_CAT`, `ERR BAD_HITS`
- `DEL <id>` -> `OK DEL <id>`; `ERR NO_ID`
- `SCAN <payload>` where payload is `cat:hits` comma segments (1..8) ->
  `SCAN <blocked> <score>`; blocked = sum of enabled rules where
  `cat == r.cat and hits >= r.hits`; score = integer clamped 0..10000.
- `LIST` -> `LIST <count> [id:name:sev:cat:hits:en] ...` sorted by id asc
- `TOP <k>` -> `TOP <m> [id:name:risk] ...` risk = sev*10+hits*2+en*50,
  sorted risk desc then id asc, m = min(k, count). `ERR BAD_K` if k <= 0.
- `STATS` -> `STATS <count> <totalhits> <mean> <median> <maxsev> <enabledRateBP>`
  all integer; mean/median floor. enabledRateBP = enabled*10000/count.
  Empty store -> `STATS 0 0 0 0 0 0`.
- `UNDO` -> `OK UNDO <n>` where n = rules restored to prior snapshot;
  `ERR NO_UNDO` when stack empty. Every mutating command pushes a snapshot.

## Scoring
score = clamp(sum over blocked rules of (sev*7 + hits*3 + 20), 0, 10000).
Integer only, no floats, no rounding ties.

## Sorting
Deterministic: numeric primary key, then ascending id.
