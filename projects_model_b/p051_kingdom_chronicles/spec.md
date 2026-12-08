# Kingdom Chronicles — Model-B CLI Contract

Deterministic, integer-only, turn-based kingdom ledger. Reads commands from
stdin (one per line) and writes canonical ASCII lines to stdout. Blank lines are
ignored, `EXIT` / `QUIT` / EOF terminate with exit code 0. Invalid input never
crashes: a single `ERR <CODE>` line is printed and the session continues.

## Domain constants

- Assets: `farm`, `barracks`, `market`, `wall` (levels `0..12`).
- Max troops per kingdom: `50000`; minimum army for a march: `100`.
- Develop cost (level `L` -> `L+1`): `(L+1) * 40` gold.
- Recruit cost per troop: `3` gold + `2` grain.
- Score: `gold + grain + troops*3 + sum(assets)*50 + holdings*120`.
- Territory token: `T<k>` with `1 <= k <= 99`; garrison `300 + 25*k`.
- March power: `sent*4 + barracks*30 + wall*20`; victory iff `power > garrison`.
- Casualties: `sent/4` on victory, `sent/2` on defeat (floor division).

## Commands

| Command | Form |
| --- | --- |
| FOUND | `FOUND id=<id> house=<name> gold=<int> grain=<int>` |
| DEVELOP | `DEVELOP id=<id> asset=<farm\|barracks\|market\|wall>` |
| RECRUIT | `RECRUIT id=<id> troops=<int>` |
| MARCH | `MARCH id=<id> target=<Tk> troops=<int>` |
| ROLLBACK | `ROLLBACK steps=<int>` |
| RANK | `RANK k=<int> [by=score\|troops\|gold] [min=<int>]` |
| REPORT | `REPORT [id=<id>]` |
| EXIT | `EXIT` / `QUIT` |

## Output lines

- `OK FOUND id=<id> score=<score>`
- `OK DEVELOP id=<id> asset=<asset> level=<level> gold=<gold>`
- `OK RECRUIT id=<id> troops=<troops> gold=<gold> grain=<grain>`
- `OK MARCH id=<id> target=<Tk> result=VICTORY|DEFEAT casualties=<n> troops=<n> territories=<n>`
- `OK ROLLBACK restored=<n> turn=<turn>`
- `RANK <pos> <id> <house> <key>` (one per selected kingdom, followed by `END RANK count=<n>`)
- `KINGDOM <id> <house> status=<active|fallen> gold=<g> grain=<n> troops=<t> score=<s> territories=<c>`
- `ASSETS farm=<v> barracks=<v> market=<v> wall=<v>`
- `STATE kingdoms=<n> turn=<t> journal=<n> gold=<sum> troops=<sum>`
- `SCORE mean=<m> median=<md> p90=<p> max=<mx> min=<mn> outliers=<o>` (global report only)
- `END REPORT kingdoms=<n>`

## Error codes

`SYNTAX` (malformed token / unknown key / duplicate key), `ARG` (missing key),
`RANGE` (numeric bounds / unknown enum value), `DUP` (kingdom id exists),
`NOT_FOUND` (unknown kingdom or asset), `LIMIT` (asset level or troop cap),
`FUNDS` (insufficient gold/grain), `EMPTY` (no journal entries or no kingdoms
for RANK). Every error keeps the session alive and exits 0 at EOF.
