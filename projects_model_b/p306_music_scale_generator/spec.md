# Music Scale Generator (Model B)

A line-oriented scale laboratory. Each non-blank input line is one command. Unknown or malformed commands print one `ERR <CODE>` line and never abort the session. `EXIT`, `QUIT`, or stdin EOF ends the program with status 0.

## Commands

- `CREATE id=<id> root=<note> scale=<name> [tempo=<40..240>]` adds a scale. IDs are unique ASCII words (letters, digits, underscore). Roots accept `C`, `C#`, ... `B` or pitch class `0..11`. Scales: `major`, `minor`, `dorian`, `pentatonic`, `blues`, `chromatic`. Tempo defaults to 100.
- `TRANSPOSE id=<id> by=<semitones>` shifts the root by `-24..24`, wrapping into one octave and accumulating the total shift.
- `REMOVE id=<id>` deletes one scale.
- `ROLLBACK steps=<0..1000>` restores the state before each of the last N mutating commands. It fails atomically with `ERR HISTORY` when N exceeds the journal.
- `FILTER [scale=<name>] [root=<note>] [min_span=<0..11>] [max_span=<0..11>]` lists matching scales by ascending ID.
- `LEADERBOARD [scale=<name>] [root=<note>] [limit=<1..20>]` ranks all matches by score descending, then ID ascending. Score is `span*100 + notes*10 + tempo`. The default limit is 5. A `SUMMARY` line reports exact floor mean, lower median, p90 span and outlier count.
- `INSPECT id=<id>` prints root, notes, profile and statistics.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR HISTORY`, `ERR EMPTY`.

## Output conventions

Successful reports start with `OK <VERB> ...`; detail rows use stable `key=value` tokens. Filtering an empty match set is successful and returns `OK FILTER count=0`. Numeric statistics are non-negative integer floors, so all four implementations share exact arithmetic.
