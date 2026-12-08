# Role Playing Battle Simulator (Model B)

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT` or `QUIT` or EOF exits 0.
Invalid commands print one `ERR <CODE>` line and the battle state is unchanged.

## Commands
- `INIT teamA=<token> teamB=<token>` resets all units, tick, and journal. Bare `INIT` uses BLUE vs RED.
- `REGISTER id=<id> side=<A|B> role=<warrior|mage|rogue|cleric> hp=<1..9999> atk=<1..999> def=<0..999> spd=<1..999>`
- `ACT actor=<id> target=<id> skill=<strike|heavy|guard|heal>` resolves one deterministic tick.
- `UNDO` restores the last pre-action snapshot.
- `STATE` prints battle summary and sorted unit rows.
- `REPORT [side=A|B] [role=<role>] [sort=hp|atk|def|spd|energy] [top=<1..20>]` filters and ranks units.
- `EXIT` terminates.

## Arithmetic
All values are integers. Role power bonuses: warrior 20, mage 30, rogue 10, cleric 5 percent.
Damage is `max(1, raw*100/(100+def))`, halved (floor, minimum 1) if the target is guarding.
Heavy costs 40 energy; other actions gain energy up to 100. Heal is same-side only.
Unit HP at zero is DOWN; a side with every unit DOWN loses.
