# Drift Legends CLI

Pure stdin -> stdout line protocol. Blank lines are ignored; `EXIT`/`QUIT`/EOF
terminate with status 0. Every invalid command emits one `ERR <CODE>` line and
never changes state.

## Commands
- `REGISTER driver=<word> car=<ae86|s15|rx7> speed=<0..300> angle=<0..90> combo=<1..20>` (`word` is 1-16 alphanumeric/underscore characters)
  Adds a run and prints score/class. Duplicate drivers are rejected.
- `UPDATE driver=<word> speed=<int> angle=<int> combo=<int>` Re-scores an existing run.
- `REMOVE driver=<word>` Deletes an existing run.
- `ROLLBACK steps=<1..50>` Restores earlier registry snapshots (capped by history).
- `FILTER car=<ae86|s15|rx7|all> min_score=<int>` Lists matches, score descending.
- `LEADERBOARD top=<1..20>` Lists the best runs, ties broken by driver name.
- `REPORT` Prints count, total, floor mean, floor median, best, spread and legends.

Score = `speed * angle * combo + car_bonus * 10 + combo * 25`.
Classes: `LEGEND` when combo >= 5 and score >= 15000, else `PRO` when score >= 8000,
else `ROOKIE`. All arithmetic uses non-negative integers.
