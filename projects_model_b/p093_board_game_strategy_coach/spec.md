# Board Game Strategy Coach (Model-B)

Deterministic stdin -> stdout coaching engine. Lines are `CMD key=value ...`; blank lines are ignored. All numbers are integers. Invalid input prints `ERR <CODE>` and execution continues; EOF or `EXIT`/`QUIT` exits 0.

## Commands
- `INIT budget=100..100000 target=1..500` resets session, players and journal.
- `REGISTER id=<token> role=1..4 pos=0..23 res=0..1000 [goal=0..100]` admits a player; total resources may not exceed budget. Capacity is 12.
- `UPDATE id=<token> [pos=] [res=] [goal=]` changes at least one field and rechecks the budget.
- `REMOVE id=<token>` removes a player.
- `EVAL id=<token>` reports score, state, recommended action and reason.
- `LEADERBOARD k=1..20 [role=1..4] [min_score=0..9999]` prints aggregate stats then ranked rows.
- `ROLLBACK steps=1..100` inverses the most recent mutations.
- `EXIT` or `QUIT` ends the session.

## Deterministic scoring
`score = pos*11 + res*2 + goal*37 + role_bonus + (goal >= target ? 100 : 0)`, capped at 9999.
Role bonuses: DIPLOMAT=7, BUILDER=12, RAIDER=5, SCOUT=9.
States: `WINNING` if goal >= target; else `PRESSURE` when pos >= 18 and res >= 250; else `MIDGAME` when pos >= 12; else `OPENING`.
Actions: `HOLD` when winning, else `BUILD` when res >= 250, else `SCOUT` when pos % 3 == 0, else `ADVANCE`.
Ranking: score descending, goal descending, resources descending, id ascending. Median uses the lower middle element.
