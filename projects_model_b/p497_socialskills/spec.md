# SocialSkills Model-B CLI

Social-skills learners register, log practice, set skill goals, inspect reports, filter by skill range, rank peers, and roll back mutations. Input is one command per line; blank lines are ignored; EOF, EXIT, and QUIT end with status 0.

Skills are `COMMUNICATION`, `EMPATHY`, `LISTENING`, `RESILIENCE`, in that fixed order. Tracks are `CAREER`, `FRIENDS`, `FAMILY`. IDs and names are 1-32 character alphanumeric/underscore/hyphen tokens. Scores, goals, counts, and thresholds are integers.

## Commands

- `REGISTER <id> <name> <track>` creates a learner with four zero scores. Duplicate ID: `ERR EXISTS`.
- `PRACTICE <id> <SKILL> <points>` logs points (0..100) and one session; final skill score may not exceed 1000: `ERR LIMIT`.
- `GOAL <id> <SKILL> <target>` sets an integer target (0..1000); zero clears the goal.
- `REPORT <id>` emits one summary line, four skill lines, and four goal lines.
- `FILTER <SKILL> <min> <max>` emits matching learners sorted by score descending, then ID ascending.
- `LEADERBOARD <SKILL> <k>` emits up to k ranked learners using the same ordering.
- `ROLLBACK <n>` restores the state before the last n mutations (clamped to available history).

All malformed input, unknown commands, missing entities, and bound violations produce a single `ERR <CODE>` line and continue. Codes: `CMD`, `ARG`, `EXISTS`, `NOT_FOUND`, `DOMAIN`, `LIMIT`, `RANGE`, `EMPTY`. Mean uses exact integer `sum(scores)*2500`; median uses the middle pair sum floor-divided by two.
