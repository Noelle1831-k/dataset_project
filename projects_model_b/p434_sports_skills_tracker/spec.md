# Sports Skills Tracker (Model B)

Line-oriented stdin/stdout engine. Blank lines are ignored; `EOF`, `EXIT`, and `QUIT` exit 0.
All mutations are journaled. Invalid input prints one `ERR <CODE>` line and never changes state.

## Commands
- `REGISTER id=<id> name=<name> sport=<sport> level=<1..5> target=<1..100000>`
- `LOG id=<id> reps=<1..10000> score=<0..100>`
- `UPDATE id=<id> [target=<1..100000>] [level=<1..5>]`
- `REMOVE id=<id>`
- `ROLLBACK [steps=<1..1000>]`
- `FILTER [sport=<sport>] [level=<1..5>] [min=<0..10000>] [sort=mastery|id|reps]`
- `LEADERBOARD [k=<1..100>]`

`id`, `name`, and `sport` are non-empty alphanumeric/underscore/dash tokens.
Mastery is `best*60 + ((min(reps,target)*10000)//target)*40//100` in basis points (0..10000).
Filter sorts descending by mastery then id unless `sort=id` (ascending id) or `sort=reps`
(descending reps then id). Leaderboard ranks by mastery, best score, reps, then id; default k=5.
Output is canonical ASCII with exact integer values.
