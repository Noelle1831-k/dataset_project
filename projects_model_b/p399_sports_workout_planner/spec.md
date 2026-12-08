# Sports Workout Planner - deterministic CLI specification

All state is in memory. Input is whitespace-tokenized, blank lines are ignored, and
command/state words are case-insensitive. Every malformed input prints one `ERR ...`
line and continues with exit status 0. `EXIT`, `QUIT`, or end-of-input stops the engine.

## Commands

`PLAN <id> <sport> <goal> <weeks> <weekly>` creates a plan. ID is 1-16 ASCII
letters/digits/underscore and is canonicalized to upper case. Sports are RUN, SWIM,
CYCLE, LIFT. Goals are ENDURANCE, POWER, RECOVERY. Weeks are 1..12 and weekly sessions
are 1..14. Capacity is `weeks * weekly`. Duplicate IDs are rejected.

`LOG <id> <sets> <reps> <load> <rpe>` appends a session. Sets 1..12, reps 1..100,
load 0..400, rpe 1..10. The sequence number is automatic. Session volume is
`sets * reps * load`; strain is `volume * rpe`. Logging beyond capacity is rejected.
A session with strain at least 6000 emits `ALERT HIGH_STRAIN`.

`ADJUST <id> <weekly> <goal>` changes the weekly target and goal. A change whose new
capacity is below the logged session count is rejected.

`REPORT <id>` prints plan identity, capacity, aggregate volume/strain, floor-average
strain, the highest-volume session (lowest sequence wins ties), a derived status, and
a technique tip. Statuses: BASE (no sessions), RECOVERY (average below 1200), BUILD
(average below 3000), PEAK (average at least 3000).

`RANK <sport> <metric> <k>` returns at most k plans of one sport, metric descending and
ID ascending. Metrics: VOLUME, STRAIN, SESSIONS. k is 1..10.

`UNDO` reverses the latest successful mutation (PLAN removes it, LOG removes its last
session, ADJUST restores the previous weekly target and goal). An empty journal prints
`ERR EMPTY`.

## Output tokens

Successful mutations begin `OK PLAN`, `OK LOG`, `OK ADJUST`, or `OK UNDO`. Reports
begin `OK REPORT`; rankings begin `OK RANK` and use `RANK pos=<i> ...` rows. Error
codes are `ERR SYNTAX`, `ERR ARG`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR CAPACITY`,
`ERR EMPTY`, and `ERR JOURNAL_FULL`.
