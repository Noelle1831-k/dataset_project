# TeamRecruiter - Model B Contract

TeamRecruiter is a deterministic stdin/stdout talent-scouting game. A scout
starts with a budget and a fixed number of roster slots, signs athletes, trains
them, releases them, undoes transactions, filters the shortlist, and audits
roster metrics. The protocol is line-oriented; blank lines are ignored.

## Commands

### INIT budget=<int> slots=<int>
Initializes a fresh club. `budget` is 0..100000000 and `slots` is 1..50. A
successful INIT clears the roster and starts a new journal snapshot.

### SIGN id=<token> name=<token> role=<ROLE> age=<int> skill=<int> potential=<int> fee=<int>
Signs one athlete. Tokens are ASCII alphanumeric plus `_ . -`, at most 32
characters. Roles are `GUARD`, `WING`, `POST` (case-insensitive, stored upper).
Age is 16..40; skill and potential are 1..99; fee is 0..1000000. IDs are unique.
The roster must have room and the fee must fit the budget. Fee is deducted.
Score is `(skill*6 + potential*3 + age_factor)/10` using non-negative integer
floor division. Age factor: <=20 -> 100, <=24 -> 80, <=28 -> 60, <=32 -> 40,
otherwise 20.

### TRAIN id=<id> gain=<int>
Spends `250 * effective_gain` budget to raise skill, capped at 99. `gain` is
1..10. Training an already-maxed athlete fails with `ERR MAXED`; the effective
gain is `min(gain, 99-skill)`.

### RELEASE id=<id>
Removes an athlete and refunds `fee/4` (floor division) to the budget.

### ROLLBACK steps=<int>
Restores the club state from `steps` state-changing operations ago. `steps` is
1..1000 and may not exceed the available journal depth. Successful operations
are INIT, SIGN, TRAIN and RELEASE. ROLLBACK truncates the replayed journal tail.

### SHORTLIST [role=ANY|GUARD|WING|POST] [min_skill=<int>] [sort=score|skill|age|fee|name] [order=asc|desc] [limit=<int>]
Defaults: `role=ANY`, `min_skill=0`, `sort=score`, `order=desc`, `limit=3`.
`min_skill` is 0..99 and `limit` is 0..100, where 0 means no limit. The primary
sort key is numeric or lexical; equal keys are broken by ID ascending. Output
starts with `OK SHORTLIST count=<n>` followed by one `PLAYER ...` line per row.

### REPORT
Emits roster size, slots, budget, floor mean skill, median skill, nearest-rank
P90 skill, floor mean score, maximum score and the count of scores >= 80.
An empty initialized roster reports zero metrics.

### EXIT / QUIT
With no arguments, terminates with status 0. EOF also terminates with status 0.

## Protocol rules
Every parse or domain failure prints one `ERR <CODE>` line and continues.
Unknown keys, missing keys, duplicate keys, malformed pairs, malformed integers,
and out-of-range values are rejected before state changes. Errors never alter
state. Unknown commands yield `ERR UNKNOWN_CMD`. Commands other than INIT and
EXIT/QUIT require a prior successful INIT and yield `ERR NO_INIT` otherwise.
Common error codes include `SYNTAX`, `TYPE`, `RANGE`, `MISSING_ARG`,
`UNKNOWN_ARG`, `ROLE`, `DUP_ID`, `NOT_FOUND`, `ROSTER_FULL`, `BUDGET`,
`MAXED`, `ROLLBACK_RANGE`, `NO_INIT` and `UNKNOWN_CMD`.

## Canonical output
Success lines begin with `OK <COMMAND>`. Numeric values are emitted as base-10
integers with no separators. All arithmetic and comparisons are exact integer
operations, making all four language implementations byte-identical.
