# SmartRoutines — Model-B Line Protocol Spec

stdin -> stdout, one command per line. Blank lines ignored. `EXIT`, `QUIT`, or EOF
terminate with status 0. Every invalid input prints `ERR <CODE>` and keeps the
process alive. All arithmetic is integer (non-negative floor division only).

## Tokens

Commands are case-insensitive; identifiers are `[a-z0-9_]+`, max 16 chars, and
are echoed lowercase. Enum tokens are case-insensitive: `goal` in
`strength|cardio|mobility`, `equip` in `none|bands|dumbbell|bike`, `muscle` in
`legs|core|arms|back|cardio`.

## Commands

```
ADD id name muscle minutes intensity equip
UPDATE id minutes intensity equip
PROFILE uid level goal minutes equip
GEN uid rid
FILTER muscle maxmin
LOG uid rid minutes effort
REPORT uid
LEADERBOARD k
ROLLBACK n
```

Bounds: exercise `minutes 1..120`, `intensity 1..5`; profile `level 1..5`,
`minutes 10..600`; log `minutes 1..300`, `effort 1..5`; `k 1..10`; `n 1..50`;
`maxmin 1..120`.

## Semantics

- `ADD` inserts a library exercise; duplicate id -> `ERR DUP`.
- `UPDATE` replaces `minutes/intensity/equip` of an existing exercise;
  missing -> `ERR NOTFOUND`.
- `PROFILE` upserts a user profile (one profile per uid).
- `GEN` builds a routine for the profile. Eligibility: compatible equipment
  (`none` always eligible) and `intensity <= min(5, level+1)`. Candidates are
  ordered by goal match (strength: legs/arms/back, cardio: cardio/legs,
  mobility: core/back), then `abs(intensity-target)` ascending, then minutes
  ascending, then id. Target intensity is `level` for strength, `level+1` for
  cardio, `2` for mobility. Greedy pack while `total+minutes <= budget`, up to
  6 entries; skipped candidates are passed over (`continue`). `load` is
  `sum(minutes*intensity)`; `focus` is the muscle with the largest
  `minutes*intensity` sum, ties broken lexicographically. Empty candidate set
  -> `ERR NOEXERCISE`; unknown uid -> `ERR NOPROFILE`; rid already used ->
  `ERR DUP`.
- `FILTER` lists exercises of one muscle with `minutes <= maxmin`, sorted by
  minutes then id.
- `LOG` requires matching profile and routine owned by that uid
  (`ERR MISMATCH` otherwise). `score = min(1000, (minutes*effort*100) //
  routine.minutes)` where `routine.minutes == 0` yields 0.
- `REPORT` prints log count, total minutes, floor average score, median score
  (even count: floor mean of the two middle values), best score, adherence
  `min(100, (total_minutes*100) // (profile.minutes*max(1,logs)))` and the
  load-weighted focus muscle across the user's routines.
- `LEADERBOARD` ranks users with logs by total score desc, total minutes desc,
  uid asc and prints the first `k`.
- `ROLLBACK n` restores the snapshot taken before the last `n` mutating ops
  (ADD/UPDATE/PROFILE/GEN/LOG). If `n` exceeds journal depth the state is
  untouched and `ERR RANGE` is printed.

## Output

```
OK ADD id=<id> total=<n>
OK UPDATE id=<id> minutes=<m> intensity=<i>
OK PROFILE uid=<uid> level=<l> goal=<g> budget=<m>
OK GEN rid=<rid> uid=<uid> entries=<n> minutes=<t> load=<lp> focus=<muscle>
OK FILTER count=<n>
EX <id> <name> <muscle> <minutes> <intensity> <equip>
OK LOG uid=<uid> rid=<rid> score=<s> total=<n>
OK REPORT uid=<uid> logs=<n> minutes=<t> avg=<a> median=<md> best=<b> adherence=<p> focus=<muscle>
OK LEADERBOARD count=<n>
LB <rank> <uid> score=<s> minutes=<m> logs=<n>
OK ROLLBACK restored=<n> depth=<remaining>
```

Error codes: `SYNTAX`, `TYPE`, `RANGE`, `DUP`, `NOTFOUND`, `NOEXERCISE`,
`NOPROFILE`, `MISMATCH`, `UNKNOWN`.
