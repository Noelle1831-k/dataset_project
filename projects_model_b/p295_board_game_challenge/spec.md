# Board Game Challenge — Model-B Specification

## Purpose
A deterministic, turn-based challenge campaign engine. Each challenge records a board scenario, difficulty, resource budget and objective. Successful moves consume energy and add objective points; history supports rollback.

## Protocol
Read one command per line from stdin. Blank lines are ignored. Every command writes zero or more canonical lines. Invalid input writes `ERR <CODE>` and exits with status 0. `EXIT` or `QUIT` stops with status 0.

## Commands
- `INIT id=<id> difficulty=<easy|normal|hard> size=<4..12> energy=<0..100> limit=<1..200> target=<1..10000>`
  Registers a new challenge in `active` state. Duplicate ids and malformed/missing fields are rejected atomically.
- `MOVE id=<id> points=<0..1000> cost=<0..100>`
  Accepts a turn only while active. Cost cannot exceed remaining energy and the move counter cannot exceed the limit. The move increments turns, consumes energy, adds points, and marks the challenge `completed` when points reach target, otherwise `failed` when energy is zero or the turn limit is reached.
- `UNDO id=<id>`
  Restores the state immediately before the latest accepted move, including status. Repeated undos form a rollback chain. With no history, returns `ERR EMPTY`.
- `SCORE id=<id>`
  Reports status, raw score, weight, weighted score, progress basis points and a star grade without mutating state.
- `QUERY [difficulty=...] [status=...] [min=<n>] [max=<n>] [sort=score|weighted|moves|id] [order=asc|desc] [top=<n>]`
  Filters registered challenges and emits a deterministic ranked result. Defaults: all difficulties/statuses, sort=weighted, order=desc, top=20.
- `STATS`
  Emits global counts plus integer mean, median and nearest-rank p90 of weighted scores, and the best challenge id.
- `EXIT` / `QUIT`
  Ends the session.

## Determinism and arithmetic
All scoring is integer arithmetic. Difficulty weights are easy=1, normal=2, hard=3. Progress is `score*10000/target` capped at 10000 (non-negative floor division). Mean and median use non-negative floor division. Ties sort by weighted score descending, moves ascending, then id ascending. No clock, randomness, files, or floating-point values are used.

## Output forms
```
OK INIT <id>
OK MOVE <id> status=<status> score=<n> energy=<n> moves=<n>
OK UNDO <id> status=<status> score=<n> energy=<n> moves=<n>
SCORE id=<id> status=<s> score=<n> weight=<n> weighted=<n> progress=<n> stars=<n>
QUERY count=<n>
RANK <rank> id=<id> weighted=<n> score=<n> status=<s>
STATS total=<n> active=<n> completed=<n> failed=<n> mean=<n> median=<n> p90=<n> best=<id|none>
```
