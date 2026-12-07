# p396_space_shooter — Space Shooter tactical simulation

Pure stdin -> stdout line protocol. One command per line, tokens separated by
whitespace. Blank lines are ignored. `EOF` or `QUIT` terminates with exit 0.
Every invalid input prints exactly one `ERR <CODE>` line (no crash).

## State

Ship: `level`, `hp`, `max_hp`, `weapon`, `shield`, `engine`, `credits`,
`kills`, `shots`. Enemies: `id` (1..16 chars, `[A-Za-z0-9_]`), `kind`
(`DRONE|TURRET|BOSS`), `x`, `y` in `[-500,500]`, `hp`, `bounty`, `alive`.
Capacity 256 enemies. Undo history keeps the last **64** pre-mutation snapshots
(older snapshots are dropped silently). `INIT` clears history.

Kind weights: DRONE 0, TURRET 20, BOSS 100.
Threat score (integer): `hp * 10 + bounty * 5 + weight`.

## Commands

`INIT <level>` — level 1..50. Resets everything.
ship: max_hp = 100+50*level, hp=max_hp, weapon=1, shield=0, engine=1,
credits=100+25*level, kills=0, shots=0.
Enemy count `n = min(10, 4 + level/3)`; for i in `[0,n)`:
kind = BOSS if (level>=3 and i==0), else TURRET if i%3==1, else DRONE;
x=(level*7+i*13)%41-20; y=(level*5+i*11)%31-15;
hp DRONE 10+2*level, TURRET 30+3*level, BOSS 200+20*level;
bounty DRONE 5+level, TURRET 12+2*level, BOSS 80+5*level;
id = "E" + (i+1).
Output: `OK INIT <level> <n>`.

`SPAWN <id> <kind> <x> <y> <hp> <bounty>` — id unique across all stored enemies
(alive or destroyed) -> else `ERR DUP`. hp 1..10000, bounty 0..10000,
x,y in [-500,500]. Output `OK SPAWN <id>`.

`MOVE <id> <dx> <dy>` — enemy must exist and be alive -> else `ERR NOTFOUND`.
dx,dy in [-50,50]. Resulting x,y must stay in [-500,500] -> else `ERR BOUNDS`.
Output `OK MOVE <id> <x> <y>`.

`FIRE <x> <y> <damage>` — x,y in [-500,500], damage 1..5000. `shots += 1`.
Effective damage `damage + weapon*5` applied to every alive enemy at exactly
(x,y); hp -= effective; if hp<=0 the enemy dies (alive=false, kills+=1,
credits+=bounty). Output `OK FIRE <hits> <destroyed>` (0 0 when nothing there).
Standing damage never carries over to floors.

`UPGRADE <module> <delta>` — module WEAPON|SHIELD|ENGINE, delta 1..5,
new tier = old+delta must be <= 10 -> else `ERR RANGE`.
cost = delta * (20 + 10*old_tier). credits must cover cost -> else `ERR CREDITS`.
SHIELD upgrade also adds 50*delta to max_hp and hp.
Output `OK UPGRADE <module> <new_tier> <cost>`.

`UNDO` — restore the most recent pre-mutation snapshot. Empty -> `ERR NOUNDO`.
Output `OK UNDO <remaining_depth>`.

`LIST <kind|ALL>` — wrong kind -> `ERR KIND`. First line `OK LIST <count>`,
then one line per alive enemy sorted by id ascending (byte order):
`<id> <kind> <x> <y> <hp> <bounty>`.

`RANK <k>` — k 1..50. Alive enemies ordered by threat descending, then bounty
descending, then id ascending. Print `n = min(k, alive)` lines after
`OK RANK <n>`: `<position> <id> <threat>` with positions starting at 1.

`STATS` — single line:
`OK STATS level=<l> alive=<a> destroyed=<d> shots=<s> kills=<k> credits=<c> hp=<hp> maxhp=<mh> meanhp=<mean> medhp=<median>`
where destroyed = enemies with alive=false, meanhp = floor(sum(alive hp)/a)
(0 when a=0), medhp = median of alive hp (middle element when odd,
floor of the two middle values averaged when even), 0 when a=0.

`STATE` — single line:
`OK STATE level=<l> hp=<hp> maxhp=<mh> weapon=<w> shield=<s> engine=<e> credits=<c> kills=<k> alive=<a> depth=<d>`.

## Error codes

`ERR CMD` unknown command, `ERR ARGS` token count / integer / id syntax,
`ERR RANGE` numeric domain, `ERR STATE` command before INIT, `ERR DUP`,
`ERR NOTFOUND`, `ERR KIND`, `ERR BOUNDS`, `ERR CREDITS`, `ERR NOUNDO`.
All keep exit code 0 and leave state unchanged.
