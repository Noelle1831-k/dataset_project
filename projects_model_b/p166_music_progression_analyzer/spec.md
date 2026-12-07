# Music Progression Analyzer (Model-B)

A stdin/stdout symbolic-harmony engine. Lines contain a command and `key=value`
arguments separated by whitespace. Blank lines are ignored. `EXIT` and `QUIT`
stop with status 0; malformed input prints one `ERR CODE` line and processing
continues.

## Commands

- `DEFINE id=<id> key=<note> mode=<major|minor> chords=<list>`
- `UPDATE id=<id> [key=<note>] [mode=<major|minor>] [chords=<list>]`
- `REMOVE id=<id>`
- `FILTER [id=<id>] [key=<note>] [mode=<mode>] [quality=<q>] [min_len=<n>]
  [max_len=<n>] [sort=<id|length|tension|complexity|density>]
  [order=<asc|desc>] [top=<n>]`
- `REPORT [top=<0..10>]`
- `ROLLBACK [n=<positive integer>]`
- `EXIT` / `QUIT`

Ids are 1..24 characters, start with an ASCII letter, then letters, digits,
`_` or `-`. Notes are A..G with optional `#` or `b`. Modes and qualities are
lowercase. A chord is `Note` (implicit `maj`) or `Note:quality`, where quality
is one of `maj`, `min`, `dim`, `aug`, `7`, `maj7`, `min7`. Progressions hold
1..16 comma-separated chords.

## Harmonic metrics

Pitch classes are C=0, C#/Db=1, D=2, ... B=11. Quality tension weights are
`maj=0`, `min=1`, `7=2`, `maj7=2`, `min7=2`, `dim=4`, `aug=5`. Root movement
tension for ascending intervals 0..11 is `0,4,3,1,2,1,4,0,3,1,2,4`.
Track tension is the sum of chord weights and movement tensions. Complexity is
`min(10000, tension*1000/length)`, using non-negative integer floor division.
Density is `distinct_root_pitch_classes*10000/length`.

## Output

Successful track line:
`TRACK id=P1 key=C mode=major len=4 tension=12 complexity=3000 density=7500 chords=C:maj,A:min,F:maj,G:7`

`FILTER` prints matching tracks followed by `RESULT count=N`. Tracks sort by
the requested primary key (id ASC by default); non-id sorts always tie-break
by id ASC. `top` truncates after sorting.

`REPORT` prints five aggregate blocks and up to `top` complexity leaders:
`REPORT tracks=... chords=... major=... minor=...`,
`LENGTH mean= median= min= max=`,
`TENSION ...`, `COMPLEXITY ...`, `QUALITY maj= min= dim= aug= 7= maj7= min7=`,
then `TOP <rank> id=<id> complexity=<n>`. Integer means and medians floor
half-sums.

## State and rollback

Every committed `DEFINE`, changed `UPDATE`, and successful `REMOVE` increments
the state version and records a full pre-mutation snapshot. `ROLLBACK n=K`
restores the snapshot before the last K mutations, discards those journal
entries, and prints
`ROLLBACK ok=1 reverted=K version=<restored> tracks=<count>`.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUPLICATE_ID`, `ERR NOT_FOUND`,
`ERR NO_HISTORY`, and `ERR UNKNOWN_COMMAND`. All errors leave state unchanged
and use process exit code 0.
