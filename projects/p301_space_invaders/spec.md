# p301_space_invaders — Deterministic Space Invaders Simulation CLI

Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic (no floating point in state).

## Model

A single run has a `tick` counter, a fleet of `Entity` rows and a projectile pool.

Entity fields: `id` (string, unique, `[A-Za-z0-9_]+`, max 24), `kind`
(`player|alien|boss|powerup`), `x`, `y` (ints, clamped to grid `0..99`), `hp`
(int >= 0), `score` (int >= 0 bounty), `active` (bool, `1`/`0`).

Projectiles: created by `SHOOT`; each has `pid`, `owner`, `x`, `y`, `dy`, `power`.

## Commands

- `INIT <width> <height>` — reset everything; width/height in `1..99`. tick=0.
- `ADD <id> <kind> <x> <y> <hp> <score>` — insert entity; error if duplicate id.
- `MOVE <id> <dx> <dy>` — clamp to grid; alien/boss move only if active.
- `SHOOT <id> <power> <dy>` — owner must exist and be active; spawns projectile
  at owner position, `pid` auto-increments from 1.
- `STEP <n>` — advance n ticks (`1..50`): move all projectiles by dy, resolve
  collisions (first projectile whose point hits an active non-player entity
  deals `power` damage; hp<=0 => active=0, run score += entity score, kill
  counter++), then deactivate any alien whose `y >= height-1` (invasion loss
  counter++). Projectiles leaving the grid are removed.
- `UNDO <n>` — roll back up to n recorded state snapshots (n>=1); each
  successful undo decrements undoDepth and prints `OK UNDO <applied>`.
- `QUERY <id>` — print `ENTITY <id> <kind> <x> <y> <hp> <score> <active>`.
- `QUERY kind <kind>` — list active entities of that kind, id-ascending.
- `QUERY range <x0> <y0> <x1> <y1>` — active entities inside the box.
- `RANK <k>` — top-k active non-player entities by (score desc, hp desc, id asc);
  print `RANK <pos> <id> <score> <hp>`.
- `STATS` — aggregated report (see below).
- `STATE` — `STATE <tick> <entities> <active> <projectiles> <score> <kills> <losses> <undoDepth>`.

## STATS output (exact)

```
STATS tick=<tick> entities=<n> active=<a> projectiles=<p>
SCORE total=<score> kills=<kills> losses=<losses>
KINDS player=<..> alien=<..> boss=<..> powerup=<..>
MEAN hp=<floor mean over active entities, 0 if none>
MAXSCORE id=<id> score=<s>
UNDO depth=<d>
```

`MAXSCORE` picks active entity with greatest score, tie -> smaller id; `id=-`
and score 0 when no active entity.

## Errors

Every invalid input prints one line `ERR <CODE>` on stdout and the run
continues. Exit code always 0. Codes: `SYNTAX`, `ARGS`, `RANGE`, `DUP`,
`NOTFOUND`, `INACTIVE`, `NOINIT`, `LIMIT`.

## Determinism

No clocks, no RNG, no file I/O. Tie-breaking always ascending id.
`INIT` required before any command except `QUIT`/`STATE` (STATE before INIT
prints `ERR NOINIT`). Max 500 entities and 200 projectiles -> `ERR LIMIT`.
