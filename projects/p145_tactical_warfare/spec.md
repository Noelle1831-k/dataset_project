# Tactical Warfare — CLI Engine Spec

Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
All integers. Errors print `ERR <CODE>` and exit code stays 0.

## Model
Battlefield has width `W` and height `H`, fixed at INIT.
At most `CAP` units (default 64) exist. Each unit: `uid`, `side` (0 = ally, 1 = enemy),
`kind` (INF=0, CAV=1, ART=2), `x`, `y`, `hp`, `atk`, `mov`, `active`.

## Commands (tokens space separated)

1. `INIT <W> <H> <CAP>` — reset state, tick 0, empty roster. W,H in [1,200], CAP in [1,64].
2. `RECRUIT <uid> <side> <kind> <x> <y> <hp> <atk> <mov>`
   — create unit. uid must be unique non-empty id (<= 16 chars, alnum/underscore).
   Bounds must hold, hp in [1,1000], atk in [0,200], mov in [0,9]. Side 0/1, kind 0/1/2.
   Capacity limit enforced.
3. `MOVE <uid> <x> <y>` — relocate unit within bounds and within `mov` Chebyshev distance.
   Fails `ERR NO_MP` if distance > mov; `ERR OCCUPIED` if another unit occupies the target.
4. `ACT <uid> <tuid>` — attack target. Requires both units exist, different sides,
   Chebyshev distance <= 1 + (kind==ART ? 2 : 0). Damage = atk + (kind==CAV ? 2 : 0)
   + terrain bonus (see below). Target hp -= damage; if hp <= 0 unit is removed (killed++).
   Attacker becomes `active=1`, tick increments by 1. Undo-able.
5. `UNDO` — revert the most recent undo-able mutation (RECRUIT/MOVE/ACT). Prints `OK <tick>`.
   Prints `ERR EMPTY_HISTORY` if the stack is empty. Undo of UNDO not allowed.
6. `QUERY <side> <kind> <x0> <y0> <x1> <y1>` — side/kind may be `*`. Print each matching
   live unit sorted by uid ascending: `U <uid> <side> <kind> <x> <y> <hp> <atk>`.
   Terminated by `END <count>`.
7. `RANK <n>` — top-n by score descending, tie by uid ascending.
   Score = hp * 10 + atk * 3 + mov * 2 + (active ? 5 : 0).
   Print `R <rank> <uid> <score>` then `END <n_printed>`.
8. `STATS` — print aggregate report lines:
   `STATS alive=<n> allies=<a> enemies=<e> hp_total=<h> hp_avg=<integer floor>`
   `KINDS inf=<i> cav=<c> art=<r> kills=<k> tick=<t>` then `END 2`.

## Terrain bonus (deterministic, no RNG)
Bonus = ((x + y) % 3 == 0) ? 2 : (((x * 7 + y * 5) % 5 == 0) ? 1 : 0)
applied to ACT damage using attacker position.

## Tie-breaking
RANK: score desc, then uid ascending lexicographic.
QUERY: uid ascending.

## Error codes
`ERR BAD_CMD`, `ERR ARGS`, `ERR NO_INIT`, `ERR DUP_ID`, `ERR CAPACITY`, `ERR NO_UNIT`,
`ERR SIDE`, `ERR KIND`, `ERR BOUNDS`, `ERR RANGE`, `ERR NO_MP`, `ERR OCCUPIED`,
`ERR SAME_SIDE`, `ERR DISTANCE`, `ERR EMPTY_HISTORY`.
