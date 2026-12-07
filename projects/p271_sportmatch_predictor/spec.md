# SportMatch Predictor — CLI Spec

Line protocol on stdin, one command per line. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid command prints one `ERR <CODE>` line and processing continues (exit stays 0).

## Commands

### TEAM <tid> <sport> <w> <d> <l> <gf> <ga>
Create or update a team record. `tid`/`sport` are alphanumeric tokens (<= 16 chars).
`w,d,l,gf,ga` are non-negative integers <= 1000000. A new tid prints `OK TEAM <tid> NEW`,
an existing tid replaces its record and prints `OK TEAM <tid> UPDATE`.

### FIXTURE <fid> <home> <away>
Register a fixture. Both teams must exist, differ, and share the same sport.
Prints `OK FIXTURE <fid>`. Fixtures get an increasing sequence number.

### PREDICT <fid>
Compute the probability distribution in basis points (sum == 10000) and print
`PREDICT <fid> <p_home> <p_draw> <p_away> <PICK> <conf>`.
A fixture can be predicted only once (`ERR DUP_PREDICT`).

Prediction model (exact integer math, no floats):
* `played = w + d + l`; `att = (gf * 100) // max(1, played)`; `def = (ga * 100) // max(1, played)`
* `form` = points (3/1/0) over the last up-to-5 evaluated fixtures of that team, so `0..15`
* `power(t, home) = 30*w + 10*d - 15*l + 25*form + att - def + (home ? 200 : 0)`
* `hs = max(1, power(home, true) + 1200)`, `as = max(1, power(away, false) + 1200)`
* `draw = (hs + as) // 3 + 300`; `total = hs + as + draw`
* `p_home = hs * 10000 // total`, `p_away = as * 10000 // total`, `p_draw = 10000 - p_home - p_away`
* PICK: `HOME` if `p_home >= p_draw && p_home >= p_away`, else `DRAW` if `p_draw >= p_away`, else `AWAY`.

### EVAL <fid> <hscore> <ascore>
Record the actual result of a predicted fixture. Prints `EVAL <fid> <ACTUAL> <correct> <skill>`.
`correct` is 1/0. Skill uses a squared-error measure in basis points, all integer:
`err_i = |flag_i * 10000 - p_i|`, `brier = (errH^2 + errD^2 + errA^2) // 10000`, `skill = 10000 - brier // 2` (floored at 0).

### UNDO
Revert the most recent mutation (TEAM create/update, FIXTURE, PREDICT, EVAL).
Prints `UNDO <TYPE> <key>`. Prints `ERR EMPTY_HISTORY` when the stack is empty.

### QUERY <sport> [ALL|PENDING|EVALUATED]
Print `QUERY <count>` then one row per matching fixture ordered by sequence:
`FIX <fid> <home> <away> <P|E> <PICK or DASH> <ACTUAL or DASH>`.

### RANK <n>
Print `RANK <k>` then up to `n` rows `RANK <pos> <tid> <points> <gd>`.
`points = 3*w + d`, `gd = gf - ga`. Order: points desc, gd desc, tid asc (byte order).

### STATS
`STATS teams=<n> fixtures=<n> preds=<n> evals=<n> correct=<n> acc_bp=<n> avg_skill=<n> avg_conf=<n>`

### HISTORY <n>
Print `HISTORY <k>` then the last `n` action records chronologically: `H <seq> <TYPE> <key>`.

## Error codes
ARG_COUNT, UNKNOWN_CMD, BAD_ID, BAD_INT, BAD_SPORT, BAD_STATUS, NO_TEAM, SAME_TEAM,
SPORT_MISMATCH, DUP_FIXTURE, NO_FIXTURE, DUP_PREDICT, NO_PREDICT, DUP_EVAL, EMPTY_HISTORY
