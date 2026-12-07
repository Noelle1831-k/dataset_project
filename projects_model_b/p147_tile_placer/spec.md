# Tile Placer (Model-B reference specification)

Tile Placer is a deterministic stdin/stdout turn simulation. Every mutation is
journalled so a table can rewind a placement, and scores use exact integer
arithmetic only.

## Board and players

`INIT rows=<2..12> cols=<2..12> [players=<1..6>] [target=<0..1000>]`

Rows and columns are zero-based. Player identifiers are `1..players`. The
initial turn belongs to player 1. `target` is a displayed goal, not an
automatic stop. Defaults are `players=2` and `target=0`.

Tile vocabulary, in canonical order: `RUBY`, `TOPAZ`, `EMERALD`, `AMBER`,
`ONYX`, with base values `9, 7, 5, 3, 1`.

## Placement and scoring

`PLACE player=<id> tile=<name> row=<r> col=<c>`

Only the player whose turn it is may place. A successful placement adds:

* the tile base value;
* `3` for every orthogonally adjacent tile of the same kind;
* `1` for every other orthogonally adjacent tile;
* `8` when the new tile completes a horizontal run of at least three equal
  tiles, and `8` for the analogous vertical run.

After the placement the turn advances cyclically. Successful placements are
journaled and increment placement counters.

`REMOVE row=<r> col=<c>` removes a filled cell immediately (it does not consume
a turn), subtracts exactly the points originally awarded for that cell, and
adds a journal entry.

`ROLLBACK steps=<0..entries>` restores the state captured immediately before
the last `steps` mutations. The remaining journal entries stay available.

`LEADERBOARD` prints one `RANK` line per player, ordered by score descending,
placement count descending, then player id ascending.

`INSPECT` with no arguments prints board counters, aggregate metrics and every
filled cell in row-major order. `INSPECT player=<id>` prints that player.
`INSPECT row=<r> col=<c>` prints one cell. Mixing the two cell keys with
`player` is invalid.

## Output and failures

Successful commands begin with `OK`, `RANK`, `BOARD`, `CELL`, or `PLAYER`.
Invalid commands print one line `ERR <CODE>` and never terminate the process.
Recognized codes: `SYNTAX`, `CMD`, `ARG`, `TYPE`, `RANGE`, `TILE`, `PLAYER`,
`NOINIT`, `TURN`, `OCCUPIED`, `EMPTY`. `EXIT`, `QUIT`, or end-of-file stops the
loop with status 0. Blank input lines are ignored.

## Determinism

No clocks, random sources, files, or external packages are used. Score and
median calculations use non-negative integer division.
