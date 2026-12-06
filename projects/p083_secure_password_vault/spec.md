# Secure Password Vault — line protocol specification

All interaction is whitespace-tokenized stdin; one reply block per command line.
Blank lines are ignored; `QUIT` or end of input exits with status 0. Unknown
commands print `ERR CMD`. Every error is printed on stdout and keeps the
process alive.

## Entities

A vault has a unique name (1..20 chars, `[A-Za-z0-9_]`). An entry belongs to
exactly one vault and stores `(id, site, password, score, grade)`. Ids are
allocated from 1 upward and are never reused (undo may restore the same id).

## Commands

* `VAULT <name>` -> `OK VAULT <name>`
* `ADD <vault> <site> <password>` -> `OK <id> <score> <grade>`
* `EDIT <id> <password>` -> `OK <id> <score> <grade>`
* `DEL <id>` -> `OK <id>`
* `UNDO` -> `OK UNDO <ADD|EDIT|DEL> <id>`
* `SEARCH <vault> <substr>` -> `LIST <n>` then `E <id> <site> <score> <grade>`
  lines, ordered by score descending then id ascending. `*` matches all.
* `RANK <k>` -> `RANK <n>` then `R <pos> <id> <vault> <score> <grade>`
  lines, global score descending then id ascending, capped at k entries.
* `STATS <vault>` -> `STATS <vault> <count> <avg> <median> <min> <max> <weak> <A> <B> <C> <D> <F>`
  where avg/median are integer floors and weak counts scores below 50.
* `GEN <len> <mode>` -> `OK <password>`; mode letters L,U,D,S select required
  character classes; generation is a fully seeded LCG (no randomness).

## Validation and error codes

`ERR ARG` wrong token count or malformed integer; `ERR NAME` bad vault name;
`ERR EXISTS` duplicate vault; `ERR LIMIT` more than 8 vaults; `ERR NOVAULT`;
`ERR SITE`; `ERR LEN` password/generation length out of range; `ERR CHAR`
character outside printable ASCII 33..126; `ERR DUP` duplicate site inside a
vault; `ERR FULL` vault or global entry capacity reached; `ERR NOID`;
`ERR MODE` bad generation mode; `ERR NOHIST` empty undo stack.

## Strength score (0..100, integers only)

`score = min(len,20)*3 + classes*6 + min(unique,8) - min(repeats,8)` clamped to
`0..100`, where classes counts lower/upper/digit/symbol presence and repeats
counts adjacent equal characters. Grades: `>=85 A`, `>=70 B`, `>=50 C`,
`>=30 D`, otherwise `F`.
