# Board Game Strategy Tracker (Model B)

Pure stdin -> stdout line protocol. Blank lines are ignored; EOF, `QUIT`, and `EXIT`
end the process with status 0. Every malformed command prints `ERR <CODE>` and the
engine continues.

## Domain
A strategy record has an id, archetype (`RUSH|CONTROL|ECON|HYBRID`), risk/focus
meters in `0..100`, an accumulated integer score, and a move count. Moves are
fielded as an action (`CLAIM|BUILD|STRIKE|ADAPT`), a board tile `0..63`, and a
commitment value `0..50`.

Move score contributions (using pre-move risk/focus):
- CLAIM: `value + tile/8`
- BUILD: `2*value + 5`
- STRIKE: `3*value + tile%6 + 5`
- ADAPT: `value + focus/4 + risk/5 + 4`
Archetype bonuses: RUSH/STRIKE +5, CONTROL/ADAPT +3, ECON/BUILD +4, HYBRID +2.
Risk changes: CLAIM -1, BUILD -2, STRIKE +3, ADAPT -1.
Focus changes: CLAIM +1, BUILD +2, STRIKE -1, ADAPT +1. Meters clamp to 0..100.

Grades: score >=120 `S`; >=80 `A`; >=40 `B`; >=10 `C`; otherwise `D`.

## Commands
- `INIT <id> <archetype> <risk> <focus>` -> `OK INIT ...`
- `MOVE <id> <action> <tile> <value>` -> `OK MOVE ...`
- `UNDO <id> <count>` -> `OK UNDO ...`
- `EVAL <id>` -> `EVAL ... grade=<G>`
- `FILTER [archetype=<A>] [min_score=<n>] [sort=score|id] [limit=<n>]`
- `REPORT` -> totals, mean, median, extrema, and per-archetype rollups
- `QUIT` / `EXIT`

## Errors
`ERR SYNTAX`, `ERR CMD`, `ERR TYPE`, `ERR RANGE`, `ERR ID`, `ERR EXISTS`,
`ERR NOTFOUND`, `ERR EMPTY`. Exit code remains 0.
