# Music Scale Builder (Model-B)

Line-oriented symbolic music engine. Every non-blank stdin line is one command.
Fields use `key=value` tokens; command names are case-insensitive. EOF, EXIT and
QUIT terminate with status 0. Invalid input emits `ERR <CODE>` and never aborts.

## Commands

- `DEFINE id=<token> name=<token> root=<0..127> octaves=<1..8>`
  Creates an empty scale. IDs are unique (1..16 chars, alnum/_/-).
- `ADD id=<token> pitch=<0..127> [label=<1..8 chars>]`
  Adds a unique MIDI pitch. A missing label defaults to its pitch class.
- `REMOVE id=<token> pitch=<0..127>`
  Removes an existing pitch.
- `FILTER id=<token> [min=<0..127>] [max=<0..127>]`
  Lists pitches inside the inclusive range.
- `REPORT id=<token>`
  Integer rollup: count, distinct labels, min, max, span, floor mean,
  `median_x2`, p25, p75 and one-octave outlier count.
- `LEADERBOARD [limit=<1..50>]`
  Ranks scales by pitch count desc, span desc, root asc, id asc.
- `INSPECT id=<token>`
  One-line canonical view of the scale.
- `ROLLBACK id=<token>`
  Pops and restores the latest pre-mutation snapshot.

## Canonical output

`ADD` and `REMOVE` report the surviving count. All pitch lists are sorted and
comma-separated. Empty reports and empty rollback journals return `ERR EMPTY`.
Error codes are `BAD_COMMAND`, `BAD_ARGS`, `BAD_VALUE`, `NOT_FOUND`,
`DUPLICATE`, `EMPTY`. Output is ASCII and prefix-stable.
