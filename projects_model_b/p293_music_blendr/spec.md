# Music Blendr (Model B)

A deterministic stdin/stdout engine for symbolic track mixing. Every score is an
integer. Input commands are case-sensitive and use `key=value` arguments.

## Commands

- `LOAD id=<id> bpm=<40..300> gain=<0..2000> beats=<1..512>`
- `UPDATE id=<id> bpm=<40..300> gain=<0..2000>`
- `REMOVE id=<id>`
- `BLEND out=<id> a=<id> b=<id> fade=<0..1000> shift=<-12..12>`
- `ROLLBACK steps=<1..100>`
- `INSPECT id=<id>`
- `LEADERBOARD metric=<bpm|gain|beats|energy> n=<1..20>`
- `EXIT` or `QUIT` (also end of file)

IDs are 1-16 characters from `A-Z a-z 0-9 _ -`. Blank lines are ignored.
Every invalid command prints `ERR <CODE>` and keeps the engine alive.

## Scoring

`energy = bpm * gain * beats // 1000` (non-negative floor division).

A blend uses integer weighted values: `fade=0` selects A, `fade=1000` selects B.
The blended gain adds `25 * shift`, then clamps to `0..2000`; beats are the
integer mean of the sources. The output track is stored as a new track.

`ROLLBACK` restores the state before the last N successful mutations. It undoes
as many steps as are available. `LEADERBOARD` sorts descending by the chosen
metric and breaks ties by ascending ID, then prints a global `SUMMARY` line with
count, mean, median, and maximum energy.

## Error codes

`SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `EMPTY`.
