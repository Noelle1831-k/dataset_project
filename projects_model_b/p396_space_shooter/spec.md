# Space Shooter — Model B CLI Specification

Pure stdin -> stdout line engine. Blank lines are ignored. `EXIT`, `QUIT`, or EOF ends
the process with status 0. All numbers are signed integers; all derived statistics
use non-negative integer floor division. Invalid input prints `ERR <CODE>` and keeps
the engine alive.

## State
Ship: `x,y` in 0..1000, `power,hull,shield` in 1..100 (shield may be 0), `fuel` 0..100,
`credits >= 0`, `score >= 0`, `kills >= 0`. Enemies have a unique `id`, one of
`scout|fighter|boss`, fixed coordinates 0..1000, `hp` 1..500, and status
`active|destroyed`.

## Commands
- `INIT power=<1..100> hull=<1..100> shield=<0..100>` resets ship and journal.
- `SPAWN id=<word> type=<scout|fighter|boss> x=<0..1000> y=<0..1000> hp=<1..500>`
  adds an active enemy; ids are unique forever within a run.
- `FIRE id=<word> damage=<1..power>` hits an active enemy. On destruction it adds
  score and credits, and increments kills.
- `MOVE dx=<-100..100> dy=<-100..100>` moves the ship if fuel covers
  `ceil((abs(dx)+abs(dy))/10)`.
- `UPGRADE stat=<power|hull|shield> amount=<1..10>` spends `amount * 8` credits and
  never exceeds 100.
- `ROLLBACK steps=<1..20>` restores the state before the nth-last mutation.
- `REPORT mode=state|enemies|stats|top` renders state, filtered enemies, aggregate
  metrics, or a top-K enemy board. `enemies` accepts optional `type`, `status`, and
  `minhp`; `top` accepts `k=<1..10>`.

## Output
Successful mutations start with `OK`. Reports emit `STATE`, `ENEMY`, `STATS`, or
`TOP` records. Errors use stable codes: `SYNTAX`, `COMMAND`, `ARG`, `RANGE`, `TYPE`,
`EXISTS`, `NOT_FOUND`, `STATE`, `POWER`, `FUEL`, `BOUNDS`, `CAP`, `CREDITS`, `EMPTY`.
