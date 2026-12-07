# Arena Clash — deterministic combat CLI

One command per stdin line: `CMD key=value ...`. Blank lines are ignored;
`EXIT`/`QUIT`/EOF terminate with status 0. Errors print `ERR <CODE>` and never abort.

- `INIT mode=<duel|team> limit=<1..64>` resets arena. Duel capacity is 2.
- `REGISTER id=<slug> hero=<blade|guard|scout> team=<red|blue> atk=<1..20> def=<0..20>`
- `STRIKE attacker=<id> target=<id> power=<0..20>` applies min(50,max(1,atk+power-def)).
- `REMOVE id=<id>`
- `ROLLBACK steps=<1..20>` restores the pre-state of the last N mutations.
- `LEADERBOARD team=<all|red|blue> status=<all|active|down> sort=<score|wins|damage|id> limit=<1..20>`
- `STATS` prints integer-only aggregate metrics.
- `EXIT` stops. Scores are wins*1000 + damage*10 + remaining hp.
