# BattleZone Deterministic Arena CLI

## Protocol
The engine reads lines from stdin and writes lines to stdout. Blank lines are
ignored. `QUIT` or EOF terminates with exit code 0. Every invalid request
prints one `ERR <CODE>` line and leaves the state unchanged. Command names and
enum values are case-insensitive.

## State
A state consists of an arena `W x H` (2..80 each), active tanks, uncollected
power-ups, destroyed-tank count, team kills and team damage. At most 200 tanks
and 100 power-ups may exist at once. IDs are 1..24 characters from
`A-Za-z0-9_`. Coordinates satisfy `0 <= x < W` and `0 <= y < H`.

Tank classes (max HP, attack, armor, firing range, initial ammo):
`LT = 60,16,2,6,4`, `MT = 80,20,4,5,3`, `HT = 100,26,7,3,2`.
All tanks start with no shield, zero kills and zero damage.

Power-ups: `REP` restores `min(25, max_hp-hp)`, `AMMO` adds 3 ammo up to 9,
`SHLD` adds one shield up to 3. Only the tank that finishes a successful MOVE
on a power-up cell collects it.

## Commands
- `INIT <w> <h>` resets all state and history. `OK INIT <w> <h>`.
- `DEPLOY <id> <team> <x> <y> <type>` creates a tank. `OK DEPLOY <id>`.
- `DROP <power-id> <x> <y> <kind>` creates a power-up. `OK DROP <id>`.
- `MOVE <id> <dx> <dy>` moves by a vector, each component in `-3..3`, not both
  zero. Destination must be in bounds and not contain another tank. Output
  `OK MOVE <id> <x> <y>`; collection appends ` PICK <power-id> <kind>`.
- `FIRE <id> <target>` fires if ammo exists, teams differ, and Manhattan
  distance is within range. Ammo decreases. Shields absorb up to 6 damage per
  charge before armor; applied damage is `max(1, residual-armor)` or 0 when the
  shield absorbs everything. Output `OK FIRE <id> <target> <damage>` and,
  when HP reaches zero, append ` DESTROYED`.
- `UNDO` restores the complete state before the most recent successful
  DEPLOY, DROP, MOVE or FIRE. `OK UNDO <action>` or `ERR EMPTY`.
- `QUERY <id>` prints `TANK <id> <team> <x> <y> <type> <hp> <maxhp> <ammo>
  <shield> <kills> <damage>`.
- `RANK <n> [ALL|A|B] [ALL|LT|MT|HT]` sorts active tanks by kills descending,
  damage descending, HP descending, then ID ascending, and prints up to n
  entries as `RANK <pos> <id> <team> <type> <kills> <damage> <hp>`, followed by
  `END RANK <count>`.
- `STATS` prints one line:
  `STATS tanks=<n> destroyed=<n> powerups=<n> total_kills=<n> total_damage=<n> avg_hp=<n> top_team=<A|B|NONE> A=<alive>/<kills>/<damage> B=<alive>/<kills>/<damage>`.
  Team kills and damage are cumulative. `top_team` compares team kills then
  damage, with any remaining tie reported as `NONE`. `avg_hp` is floor division.

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR INIT`, `ERR ID`, `ERR TEAM`, `ERR TYPE`,
`ERR KIND`, `ERR BOUNDS`, `ERR FULL`, `ERR NOTFOUND`, `ERR OCCUPIED`,
`ERR AMMO`, `ERR FRIENDLY`, `ERR SELF`, `ERR RANGE`, `ERR EMPTY`.
