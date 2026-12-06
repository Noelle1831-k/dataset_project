# Sports Referee Simulator — Behavioral Contract

Pure stdin to stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.

## State
One match per process: sport (`SOCCER`, `BASKET`, `HOCKEY`), two team names, two scores, up to 32 players, up to 256 scoring plays, up to 256 fouls and up to 256 undo records. Players are registered implicitly on first `SCORE`/`FOUL` mention.

## Commands
- `INIT <sport> <home> <away>` — start a match. Teams must be valid distinct names (letters, digits, `_`, 1..16 chars). Repeating INIT is `ERR REINIT`.
- `SCORE <team> <player> <points>` — award points. `SOCCER` accepts exactly 1; `BASKET`/`HOCKEY` accept 1..3. Player must not be ejected.
- `FOUL <team> <player> <severity>` — severity 1..3. The opposing team receives penalty points from the sport table: SOCCER 0/1/2, BASKET 1/2/3, HOCKEY 2/4/6. Severity 3 ejects the player; in SOCCER a second severity-2 foul on the same player also ejects (second yellow).
- `UNDO` — revert the most recent effective SCORE/FOUL, restoring points, foul counts, yellow counts and ejection state.
- `STATE` — one-line match summary.
- `TEAM <team>` — team score plus player rows sorted by name.
- `RANK [k]` — top k players (default 5, k in 1..32) by points desc, fouls asc, name asc.
- `STATS` — aggregate play statistics with integer-only arithmetic.

## Outputs
`OK INIT <sport> <home> <away>`
`OK SCORE <player> team=<team> pts=<p> score=<h>-<a>`
`OK FOUL <player> team=<team> sev=<s> pen=<p> score=<h>-<a>` (+ `EJECT <player>` when ejected)
`OK UNDO <SCORE|FOUL> <player>`
`STATE sport=<s> home=<h> away=<a> score=<x>-<y> players=<n> plays=<n> fouls=<n> ejected=<n> undo=<n>`
`TEAM <name> score=<s> players=<n>` then `P <name> pts=<p> fouls=<f> yellow=<y> ejected=<0|1>`, then `END`
`RANK <n>` then `<i> <name> pts=<p> fouls=<f>`, then `END`
`STATS plays=<n> points=<n> fouls=<n> mean=<n> median=<n> max=<n> foul_bps=<n>`
`ERR ARGS|CMD|SPORT|TEAM|PLAYER|POINTS|SEVERITY|NOINIT|REINIT|EJECTED|CAPACITY|UNDO`

Every error prints exactly one line on stdout and never terminates the process. Exit code stays 0.
