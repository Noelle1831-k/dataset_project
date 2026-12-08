# Quest Difficulty Analyzer (Model B)

A deterministic stdin/stdout RPG quest analysis engine. Blank lines are ignored.
Every invalid command or argument prints `ERR <CODE>` and the process continues
with exit status 0. `EOF`, `EXIT`, and `QUIT` stop cleanly.

## Commands

- `REGISTER id=<id> tier=<1..5> enemy=<0..1000> skills=<0..20> time=<0..600>`
- `UPDATE id=<id> [tier=..] [enemy=..] [skills=..] [time=..]`
- `REMOVE id=<id>`
- `FILTER [tier=..] [min=<bp>] [max=<bp>] [sort=id|score|enemy] [order=asc|desc] [top=<1..100>]`
- `LEADERBOARD k=<1..100>`
- `ROLLBACK n=<1..50>`
- `EXIT` or `QUIT`

Difficulty score (basis points, 0..10000):
`1000 + (tier-1)*600 + enemy*4 + skills*260 + time*5`, capped at 10000.
Bands: easy `<3500`, moderate `<5500`, hard `<7500`, brutal otherwise.
An alert is emitted for score `>=8000`.

## Canonical output

`OK REGISTERED id=<id> score=<n> band=<name> alert=<yes|no>`
`OK UPDATED id=<id> score=<n> band=<name> alert=<yes|no>`
`OK REMOVED id=<id>`
`QUEST id=<id> tier=<n> enemy=<n> skills=<n> time=<n> score=<n> band=<name> alert=<yes|no>`
`FILTER count=<n>` followed by one `QUEST ...` line per match.
`LEADERBOARD count=<n> mean=<n> median=<n> p90=<n>` followed by rank lines
`RANK <n> ...`. Empty leaderboards produce `ERR EMPTY`.
`OK ROLLBACK reverted=<n> remaining=<n>`

Error codes: `ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR EMPTY`, `ERR RANGE`. Ties in ranking sort by score desc, then id asc.
