# Strategic Conquest

Pure stdin/stdout deterministic campaign engine. Blank lines are ignored; `EXIT` or `QUIT`
ends the stream with status 0. Every invalid request prints exactly one `ERR CODE` line
and processing continues.

## Commands

- `INIT provinces=N` builds N (2..12) provinces `P1..PN` with cyclic terrain. All start
  neutral with garrison `6 + (index % 4)*2`, value `5 + (index*3) % 9`, and turn 0.
  INIT is accepted once per session.
- `REGISTER army=ID owner=ID strength=N` creates a unique army (strength 1..999).
- `ACT army=ID target=PID` resolves one turn. Friendly ownership reinforces and consumes
  the army. Otherwise attack `2*strength + terrain attack bonus` versus defense
  `2*garrison + terrain defense bonus`. Attack wins ties: province changes owner,
  garrison becomes `1 + (attack-defense)//5`, army loses `defense//7`. A failed attack
  leaves the owner, garrison loses `attack//6`, army loses `defense//6`. Strength never
  drops below 1 and garrison never below 1.
- `ROLLBACK steps=N` restores the snapshot before the last N mutations.
- `FILTER [owner=ID] [terrain=T] [status=neutral|held] [min_garrison=N]` lists matching
  provinces ordered by province index.
- `REPORT [top=N]` prints owner score statistics and a descending leaderboard. A score is
  `10*value sum + 3*strength sum + 2*province count`; ties sort by owner name.
- `EXIT` / `QUIT` terminates.

## Terrain bonuses (attack, defense)

plains `(3,1)`, hills `(1,3)`, forest `(2,2)`, fortress `(0,5)`.

## Output shapes

`OK INIT provinces=6 turn=0`

`OK REGISTER army=A1 owner=red strength=20 turn=0`

`OK ACT army=A1 target=P2 result=captured owner=red garrison=1 strength=18 turn=1`

`OK ROLLBACK steps=1 entries=0 turn=0`

`OK FILTER count=2` followed by
`PROVINCE id=P2 owner=red terrain=hills garrison=3 value=8 status=held`

`OK REPORT owners=2 provinces=4 armies=1 mean_score=66 median_score=65 p90_score=...`
followed by
`RANK rank=1 owner=red score=130 provinces=2 armies=1 strength=10 garrison=4`

## Error codes

`ERR SYNTAX`, `ERR CMD`, `ERR ARG`, `ERR BOUNDS`, `ERR STATE`, `ERR EXISTS`,
`ERR NOTFOUND`, `ERR EMPTY`, `ERR RANGE`. Exit code is always 0.
