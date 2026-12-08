# Battlefield Showdown - Model B

Deterministic stdin/stdout battle simulation. Each non-blank line is one command;
tokens are `COMMAND key=value ...`. Invalid input prints one `ERR <CODE>` line and
processing continues. `EXIT`, `QUIT`, or EOF ends with status 0.

## Commands
- `INIT unit=<callsign> team=<ALPHA|BETA> weapon=<RIFLE|SMG|SNIPER|SHOTGUN> [hp=100..1000] [armor=0..80]`
- `ENGAGE attacker=<callsign> target=<callsign> [tactic=<ASSAULT|COVER|FLANK>]`
- `SECURE unit=<callsign> zone=<ALPHA|BRAVO|CHARLIE>`
- `ROLLBACK steps=<1..64>`
- `QUERY view=<STATE|UNITS|TEAM|ZONES> [team=] [status=] [weapon=] [min_hp=] [sort=] [order=] [limit=]`
- `REPORT [metric=<DAMAGE|KILLS|HP|SCORE>] [limit=1..20]`
- `EXIT` / `QUIT`

Combat uses exact integer basis points. Zone pressure is signed (-100 ALPHA..100 BETA),
with a holder at absolute pressure >= 60. All output and tie-breaking is deterministic.
