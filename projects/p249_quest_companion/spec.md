# Quest Companion

A deterministic stdin/stdout quest tracking engine. Commands are whitespace separated and case-sensitive. Blank lines are ignored. EOF or QUIT exits with code 0.

## Commands
- INIT: clear quests and undo history. Prints `OK INIT`.
- QUEST id title category difficulty reward: create a quest. id is a positive integer, difficulty 1..5, reward 0..10000. Prints `OK QUEST <id>`.
- OBJ id weight description: add an objective (weight 1..100) to a quest, max 12. Prints `OK OBJ <id> <objective_count>`.
- DO id index: mark 1-based objective index complete. Prints `OK DO <id> <index> <progress_bp> <OPEN|DONE>`.
- UNDO: revert the most recent successful QUEST/OBJ/DO operation. Prints `OK UNDO <QUEST|OBJ|DO> <id>`, or `ERR EMPTY`.
- QUERY ALL|OPEN|DONE: list quests (sorted by id). First line `QUESTS <n>`, then `Q <id> <category> <difficulty> <reward> <progress_bp> <status> <done>/<total> <title>`.
- QUERY CAT category: list matching category using the same lines.
- QUERY ID id: print `DETAIL ...` plus objective lines `O <index> <weight> <0|1> <description>`.
- RANK k: print top k quests by readiness: progress_bp descending, reward descending, id ascending. First line `RANK <n>`, then `R <position> <id> <progress_bp> <reward> <title>`.
- STATS: print `STATS quests=<n> open=<n> done=<n> objs=<n> done_objs=<n> reward_total=<n> progress_avg=<bp>`.
- QUIT: exit 0.

Progress is floor(sum_completed_weights * 10000 / total_weights); an empty quest has 0. A quest is DONE only when it has objectives and every objective is complete. Successful mutations are undoable. Invalid input prints one ERR line and execution continues. Errors: SYNTAX, ARG, DUP_ID, NO_QUEST, CAP, INDEX, DONE, EMPTY, MODE.
