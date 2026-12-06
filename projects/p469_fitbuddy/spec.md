# FitBuddy - Workout Plan Engine

Line protocol CLI. One command per line, tokens separated by spaces.
Blank lines are ignored. `QUIT` or EOF exits with code 0.

Commands:
- ADDEX <id> <name> <muscle> <equip> <intensity> <minutes> <sets> <cal>
- UPDEX <id> <intensity> <minutes> <sets> <cal>
- DELEX <id>
- SETGOAL <loss|gain|endurance> <beginner|intermediate|advanced> <none|dumbbell|barbell|machine>
- PLAN <n>
- LOG <day> <exid> <minutes>
- UNDO <k>
- LIST <all|muscle|equip|intensity> <value>
- RANK <cal|intensity|minutes> <k>
- STATS

Muscles: chest back legs shoulders arms core.
Error codes: ERR CMD, ERR ARG, ERR ID, ERR DUP, ERR NOEX, ERR RANGE,
ERR MUSCLE, ERR LEVEL, ERR EQUIP, ERR GOAL, ERR NOPOOL, ERR NOGOAL.

PLAN picks exercises by goal score with muscle-group diversity, deterministic
tie-break on ascending id. kcal = (cal * minutes) // 30 (exact integers).
