# SocialSkills — CLI Contract

Line protocol on stdin/stdout. One command per non-blank line, tokens separated by
whitespace. `EOF`, `QUIT` or `quit` terminate with exit code 0. All failures print a
single `ERR <CODE>` line and keep the engine alive (exit code stays 0).

## State

Each user holds three integer skill scores (0..1000, initial 200):
`communication`, `empathy`, `listening`, plus `xp` (>=0), `minutes` (>=0) and one goal
target per skill (0 means "no goal").

## Commands

* `USER <uid> <name>` — create a user. uid: 1..16 chars `[A-Za-z0-9_]`, name: 1..20
  chars `[A-Za-z0-9_-]`. Prints `OK USER <uid>`. Duplicate uid -> `ERR DUP_USER`.
* `SCORE <uid> <skill> <delta>` — delta in -100..100, score clamped to 0..1000.
  Prints `OK SCORE <uid> <skill> <score>`. Missing user -> `ERR NO_USER`.
* `LOG <uid> <skill> <minutes>` — minutes in 1..600; score += minutes//10 (clamped),
  xp += minutes, minutes += minutes. Prints `OK LOG <uid> <skill> <score>`.
* `GOAL <uid> <skill> <target>` — target in 0..1000. Prints `OK GOAL <uid> <skill> <target>`.
* `DEL <uid>` — remove user. Prints `OK DEL <uid> <name>`; missing -> `ERR NO_USER`.
* `UNDO <n>` — revert up to n (1..100) most recent state-changing actions in reverse
  order. Prints `OK UNDO <reverted>`.
* `TOP <k> <skill>` — k in 1..100. Rank by that skill score desc, then xp desc, then uid
  asc. Lines `RANK <i> <uid> <name> <score> <xp>`; `EMPTY` when no users.
* `STATS` — five lines:
  `USERS <n>`, `MINUTES <sum>`, `XP <sum>`, `LEADER <uid> <score-sum>` (`LEADER - 0` when
  empty), `AVG <comm> <emp> <lis>` (integer floor averages, 0 when empty),
  `GOALS <achieved> <defined>`.

## Errors

`ERR CMD` unknown command, `ERR ARG` wrong token count, `ERR SYNTAX` malformed token,
`ERR RANGE` numeric out of bounds, `ERR DUP_USER`, `ERR NO_USER`.
