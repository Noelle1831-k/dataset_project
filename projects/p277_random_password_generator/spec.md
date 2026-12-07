# Random Password Generator (line protocol)

The engine manages named password profiles and generates passwords from a fixed
xorshift32 stream. Input is read from stdin; blank lines are ignored. Every
command writes a deterministic response to stdout and exits 0. `QUIT` or EOF
ends the session.

## Profile commands
- `SEED <n>` sets the PRNG seed (1..2147483647) and responds `OK SEED <n>`.
- `ADD <name> <length> <classes> <noambig>` creates a profile. `classes` is a
  non-empty subset of `u` (uppercase), `l` (lowercase), `d` (digits), `s`
  (symbols). `noambig` is 0 or 1 and removes `Il1O0o` from the pools.
- `UPDATE <name> <length> <classes> <noambig>` replaces a profile configuration.
- `DEL <name>` removes a profile.
- `LIST [all|u|l|d|s|clean]` lists matching profiles sorted by name, one
  `ITEM <name> <length> <classes> <noambig>` line each, then `OK LIST <count>`.
- `UNDO` restores the state before the latest successful ADD/UPDATE/DEL.

## Generation and analysis
- `GEN <name> <count>` emits `count` lines `PASS <name> <password>`, then
  `OK GEN <name> <count>`. Every selected class occurs at least once; the
  remaining positions and a deterministic Fisher-Yates shuffle consume the
  same integer stream.
- `CHECK <password>` emits `CHECK <score> <classes> <unique> <ambiguous>`.
- `RANK <k>` emits `RANK <position> <name> <capacity>` for the best profiles,
  ties broken by ascending name, then `OK RANK <count>`.
- `STATS` emits one aggregate line for profiles and generated passwords:
  `STATS profiles=<p> generated=<g> mean_len=<m> median_len=<med> min_score=<mn> max_score=<mx>`.

## Errors
Unknown or malformed requests print `ERR <CODE>` without terminating the
session. Codes include SYNTAX, NAME, EXISTS, NOTFOUND, LENGTH, CLASSES, FLAG,
COUNT, PASSWORD, SEED, FULL, EMPTY, ARG and UNKNOWN.
