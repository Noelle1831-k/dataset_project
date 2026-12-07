# Laser Defender CLI

Pure stdin to stdout simulation. Blank lines are ignored. `QUIT` or EOF exits 0.

## Commands
- `INIT <hull> <energy> <shield> <laser>`: reset the ship and world. hull/energy 10..1000, shield 0..50, laser 1..10.
- `SPAWN <E|O|P> <id> <x> <y> <hp> <threat>`: add an enemy, obstacle, or power-up. Coordinates -100..100, at most 64 entities.
- `FIRE <id> <power>`: attack an enemy. Energy cost is `2*power`; damage is `laser*power+2`.
- `MOVE <dx> <dy>`: move by -5..5 in each axis. Enemies and obstacles block. Power-ups are collected.
- `SHIELD <amount>`: add shield points at an energy cost of `2*amount`; cap 50.
- `UNDO <n>`: restore the state from before the last n successful mutations.
- `QUERY <STATE|LIST|RANK|NEAR|STATS>`: report state, sorted entities, top threats, nearby entities, or aggregate statistics.
  - `QUERY NEAR <x> <y> <radius>` uses Chebyshev distance.

After every successful FIRE, MOVE or SHIELD the tick increases. Living enemies within Chebyshev distance 5 then deal `threat` damage; shield absorbs first. A ship at zero hull is DESTROYED until reinitialized.

## Output
Successful commands emit one or more uppercase protocol lines. Invalid input emits `ERR <CODE>` on stdout and never changes state. All arithmetic is exact integer arithmetic and all ties use ascending ASCII id order.
