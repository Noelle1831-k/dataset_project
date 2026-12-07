# Sports Injury Prevention Tracker

A deterministic stdin/stdout line protocol for athlete readiness and rehabilitation tracking.

## Commands

- `REGISTER id=<token> sport=<sport> readiness=<0..100> [name=<token>]`
  Creates an athlete. Sports: running, soccer, basketball, swimming, cycling, tennis.
- `LOG athlete=<id> injury=<token> severity=<1..5> days=<1..365>`
  Records an open injury episode and assigns `E<n>` identifiers.
- `UPDATE episode=<id> progress=<0..100>`
  Changes rehabilitation progress. Progress 0 is `open`, 1..99 is `rehab`, 100 is `cleared`.
- `PLAN athlete=<id>`
  Prints an integer prevention score, episode counters, average severity, median days, and advice.
- `FILTER [sport=<sport>] [status=<open|rehab|cleared>] [min_severity=<1..5>]`
  Lists matching episodes ordered by severity descending, days descending, then episode id ascending.
- `LEADERBOARD top=<1..20> [sport=<sport>]`
  Ranks athletes by prevention score descending, then athlete id ascending.
- `ROLLBACK steps=<1..100>`
  Reverts the most recent state-changing commands. All history can be reverted.

`EXIT` and `QUIT` end the session. EOF also exits successfully. Blank lines are ignored.
Every response starts with `OK` or `ERR`. Invalid input never changes state and exits 0.

## Numeric policy

All arithmetic is integer-only. Prevention score is readiness minus active-episode penalties:
`severity * 4 + (progress < 50 ? 2 : 0) + days / 30`, clamped to 0..100.
Advice is `CLINICAL` for score < 50 or at least two active episodes, `MOBILITY` for score < 70,
otherwise `DYNAMIC`. Output field order is fixed for cross-language parity.
