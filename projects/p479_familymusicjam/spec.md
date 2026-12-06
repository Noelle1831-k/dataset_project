# FamilyMusicJam — headless line-protocol engine

FamilyMusicJam is a family music workshop. A family builds a jam session out of
*clips* (one clip per instrument part). The engine stores clips, supports
mutation with full undo, ranks/filters them, packs them into parallel lanes for
playback and reports integer-only aggregate statistics.

## Protocol

One command per line, whitespace separated tokens. Blank lines are ignored.
`QUIT` (or end of input) terminates with exit code `0`. Unknown commands and
invalid arguments print `ERR <CODE>` and never terminate the session.

Error codes: `SYNTAX`, `ARG`, `RANGE`, `DUP`, `MISSING`, `EMPTY`.

Track id: 1..16 chars, first char an ASCII letter, remaining ASCII letters,
digits, `_` or `-`. Tempo is BPM, duration and start are milliseconds.

Instruments: `piano`, `drums`, `guitar`, `bass`, `flute`, `strings`.

## Commands

### ADD <id> <instrument> <tempo> <start> <duration> [volume] [muted]

tempo `40..240`, start `0..120000`, duration `100..30000`, volume `0..100`
(default `70`), muted `0|1` (default `0`). Reply `OK ADD <id>`.
Duplicate id -> `ERR DUP`; bad integer -> `ERR ARG`; out of bounds -> `ERR RANGE`.

### SET <id> <field> <value>

field is one of `instrument`, `tempo`, `start`, `duration`, `volume`, `muted`.
Reply `OK SET <id>`. Unknown id -> `ERR MISSING`.

### DEL <id>

Reply `OK DEL <id>`. Unknown id -> `ERR MISSING`.

### UNDO

Pops one mutation record and replays its inverse (add->remove, set->restore
previous value, del->re-insert the removed track). Reply `OK UNDO`.
Empty stack -> `ERR EMPTY`.

### LIST [instrument|*] [sortKey] [limit]

sortKey is one of `id`, `tempo`, `duration`, `score` (all ascending, ties broken
by ascending id). limit is `0..1000`, absent means no limit. Emits one
`TRACK <id> <instrument> <tempo> <start> <duration> <volume> <muted>` line per
selected clip followed by `COUNT <n>`.

score of a clip = `(duration / 100) * tempo + (muted ? 0 : volume * 10)`, all
integer floor arithmetic on non-negative values.

### MIX

Greedy first-fit lane packing: clips ordered by `(start, id)`; each clip is
placed in the lowest-index lane whose last end `<= start`, otherwise a new lane
is opened. Emits `LANE <lane> <id> <start> <end>` per clip in lane order, then
`LANES <count>` and `SPAN <maxEnd>`.

### STATS

`STATS count=<n> total_duration=<n> mean_tempo=<n> median_duration=<n>
min_tempo=<n> max_tempo=<n> muted=<n> instruments=<n> total_score=<n>`

`mean_tempo` is floor(sum/count), `median_duration` is the lower median
(sorted index `(n-1)/2`). Empty store reports all zeros.
