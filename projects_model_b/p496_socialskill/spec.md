# SocialSkill CLI Protocol

Input is a whitespace-tokenized stdin line protocol. Blank lines are ignored. Every command
uses `key=value` arguments. All successful mutations print one `OK` line; reports print
canonical records. Errors print `ERR <CODE>` and never stop the session. `EXIT`, `QUIT`, or
EOF ends with status 0.

Skills: `communication`, `empathy`, `listening`, `teamwork`.
Users start with every skill at 0 points and a goal of 100. Numeric values are integers.
Progress percentages are basis points: `min(10000, points * 10000 // goal)`.

## Commands
- `REGISTER id=<id> name=<name> focus=<skill>` creates a user. IDs are 1..24 token chars;
  names are 1..32 token chars; duplicate IDs are rejected.
- `PRACTICE id=<id> skill=<skill> points=<1..100>` adds points. A user may hold at most
  1000 total points.
- `GOAL id=<id> skill=<skill> target=<1..1000>` replaces one skill goal.
- `REPORT id=<id>` prints USER, four SKILL lines, TOTAL, FOCUS, and ADVICE.
- `LEADERBOARD skill=<skill> [limit=<1..50>]` ranks points descending, id ascending.
  The default limit is 5.
- `MATCH id=<id>` chooses the peer maximizing `sum(10000 - abs(pct_a - pct_b))` over four
  skills; ties break by id ascending.
- `ROLLBACK [steps=<1..50>]` restores prior successful mutation snapshots. Default is 1.
- `EXIT` / `QUIT` ends the session; arguments are rejected.

Levels by total points: `novice` below 100, `developing` below 250, `capable` below 500,
otherwise `confident`.

Errors: `CMD` unknown command, `ARGS` missing/extra/duplicate keys, `VALUE` malformed token
or type, `RANGE` numeric bounds, `EXISTS` duplicate id, `NOUSER` unknown id, `EMPTY` no
eligible records, `LIMIT` practice cap, `HISTORY` too many rollback steps.
