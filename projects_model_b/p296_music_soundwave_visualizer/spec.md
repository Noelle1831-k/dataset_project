# Music Soundwave Visualizer (Model B)

A deterministic stdin/stdout engine for symbolic waveform projects. Every track
is validated and transformed into integer-only visual metrics. No clock, RNG,
media file, or external service is used. Blank input lines are ignored.

## Commands

### REGISTER
`REGISTER <id> bpm=<40..240> duration=<1000..600000> style=<wave|bar|radial|particle> color=<amber|cyan|magenta|lime|ice> [zoom=<50..200>]`
Creates a track. The default zoom is 100. IDs are 1..16 characters from
letters, digits, underscore, or hyphen. Duplicate IDs fail.

### UPDATE
`UPDATE <id> <key=value> ...`
Changes one or more of `bpm`, `duration`, `style`, `color`, `zoom`. Validation
is atomic: an invalid field leaves the track unchanged. A valid update creates
one rollback snapshot.

### REMOVE
`REMOVE <id>`
Deletes an existing track and records one rollback snapshot.

### ROLLBACK
`ROLLBACK <positive steps>`
Restores the registry to the state before that many most recent mutations.
Rolling back farther than the journal depth is an error.

### FILTER
`FILTER <field><op><value> [limit=<0..100>] [sort=<field>] [order=<asc|desc>]`
Supported comparison operators are `==`, `!=`, `<`, `<=`, `>`, `>=`; `=` is
also accepted for equality. Numeric fields: `bpm`, `duration`, `zoom`, `score`,
`peak`, `energy`, `complexity`. Text fields: `id`, `style`, `color`, `band`.
Text fields allow only `==` and `!=`. `limit=0` means no limit. Sorting is
multi-key: the chosen field with the requested direction, then ID ascending.

### REPORT
`REPORT [id=<id>]`
With no argument, emits aggregate active-track statistics. With an ID, emits a
detailed visual metric record. An empty registry is an error.

### EXIT
`EXIT` or `QUIT` ends the process with status 0. End of input also exits 0.

## Integer visual model

Track IDs feed a bounded 131-polynomial checksum. Style band factors and color
biases combine with BPM, duration, and zoom to produce `low`, `mid`, `high`,
`peak`, `energy`, `complexity`, and a 0..10000 `score`. All divisions are
integer floor divisions of non-negative values. `band` is the strongest one of
low/mid/high, with low winning ties, then mid.

## Diagnostics

Errors are one line beginning with `ERR` and never terminate the process:
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR EMPTY`, `ERR ROLLBACK_DEPTH`, `ERR UNKNOWN`. Every command and error exits 0.
