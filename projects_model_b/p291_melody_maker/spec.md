# Melody Maker — Model-B specification

## Protocol
One command per stdin line. Tokens are whitespace-separated; the first token is the
command and every remaining token is `key=value`. Blank lines are ignored. `EOF` or
`EXIT` ends the session with status 0. Errors print one `ERR <CODE>` line and never
terminate the session. Numeric values are decimal integers only.

## Domain
A track has a unique id, one preset style (`pop jazz classical rock folk edm`),
one instrument (`piano guitar violin flute synth drums`), a tempo (`40..240`),
and at most 64 ordered notes. A note has a scientific pitch (`C0` through `G9`,
optional `#`), duration in whole beats (`1..8`), and velocity (`1..127`).
Note indices exposed to the CLI are one-based. All metrics use integer floor
division; negative values are rejected rather than rounded.

## Commands and successful output
- `REGISTER id= style= instrument= [tempo=120]` -> `OK REGISTERED id=... style=... instrument=... tempo=...`
- `APPEND id= note= dur= vel=` -> `OK APPENDED id=... index=... note=... midi=... dur=... vel=... beats=...`
- `UPDATE id= index= [dur=] [vel=]` (at least one field) -> `OK UPDATED id=... index=... dur=... vel=... beats=...`
- `REMOVE id= index= | id= all=1` -> `OK REMOVED id=... index=... notes=...` or `OK REMOVED id=... all notes=...`
- `ROLLBACK id=` restores the snapshot before the latest mutation -> `OK ROLLBACK id=... notes=... beats=...`
- `QUERY [style=] [instrument=] [min_notes=] [max_notes=] [sort=id|notes|beats|avgdur] [order=asc|desc] [limit=]`
  prints `OK QUERY count=N`, then `TRACK ...` rows.
- `LEADERBOARD metric=beats|notes|avgdur|velocity [style=] [limit=3]`
  prints `OK LEADERBOARD count=N`, then `RANK rank=... id=... metric=... value=...`.
- `REPORT id=` prints `OK REPORT id=... style=... instrument=... tempo=... notes=... beats=... avgdur_bp=... low=... high=... range=... velavg=... density_bp=...`.

Track rows and reports expose `low`/`high` as the lowest/highest MIDI pitch; an
empty track uses `-1` for both. `avgdur_bp = floor(beats*10000/notes)`,
`velavg = floor(sum(velocity)/notes)`, `density_bp = floor(notes*10000/beats)`.
Leaderboard values are beats, notes, average duration basis points, or total
velocity. Sorting is descending for the leaderboard and ascending for QUERY,
with id ascending as the final tie-breaker. QUERY descending flips the chosen
primary key only, never the id tie-breaker. Default limit is 10 for QUERY and 3
for LEADERBOARD.

## Error codes
`ERR CMD` unknown command; `ERR SYNTAX` malformed tokens/keys/duplicates;
`ERR ARG` out-of-range or invalid enumerated value; `ERR NOT_FOUND` unknown id;
`ERR EXISTS` duplicate id; `ERR INDEX` bad note index; `ERR LIMIT` note capacity;
`ERR EMPTY` rollback with no snapshot.

## Journals
Before every successful APPEND, UPDATE, or REMOVE, the complete pre-mutation
track state is appended to that track's journal. ROLLBACK consumes exactly one
snapshot. Failed operations never create snapshots. The journal is bounded at
128 snapshots per track; oldest snapshots are discarded first.
