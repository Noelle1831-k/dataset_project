# PaintPal CLI Contract

PaintPal is a symbolic brush-stroke registry for digital painting sessions.
It reads whitespace-separated commands from stdin and writes canonical lines to stdout.
Blank lines are ignored. `EXIT`, `QUIT`, and EOF terminate with status `0`.
Every malformed command emits one `ERR <CODE>` line and leaves state unchanged.

## Entities

A stroke has `id`, `brush`, `size`, `opacity`, and `blend`.
- `id`: 1-16 characters, letters, digits, `_` or `-`.
- `brush`: `PENCIL`, `INK`, `AIRBRUSH`, `MARKER`, or `CHALK`.
- `size`: integer in `1..512`.
- `opacity`: integer basis points in `0..10000`.
- `blend`: `NORMAL`, `MULTIPLY`, `SCREEN`, or `OVERLAY`.

## Commands

### `ADD <id> <brush> <size> <opacity> <blend>`
Registers a stroke. Duplicate IDs are rejected.
Output: `OK ADD id=<id> total=<count>`

### `UPDATE <id> <key>=<value> ...`
Changes one or more of `size`, `opacity`, `blend`. Keys may repeat only as an error.
Output: `OK UPDATE id=<id> changed=<number-of-keys>`

### `REMOVE <id>`
Deletes an existing stroke.
Output: `OK REMOVE id=<id> total=<count>`

### `ROLLBACK <steps>`
Restores the state before the most recent `steps` successful mutations.
The effective count is capped by available history; history is truncated at that point.
`0` is a valid no-op.
Output: `OK ROLLBACK steps=<effective> total=<count>`

### `FILTER [key=value ...]`
Supported optional keys: `brush`, `blend`, `min`, `max`, `sort`, `limit`.
Defaults: any brush/blend, opacity range `0..10000`, `sort=opacity_desc`, `limit=10`.
Sort modes: `opacity_desc`, `size_asc`, `id_asc`, `recent`; every mode uses ID ascending as
its final tie-break. `limit` is `0..50`. `min`/`max` are basis points and must satisfy `min<=max`.
Output:
```
FILTER matched=<matches> shown=<shown>
ROW id=<id> brush=<brush> size=<size> opacity=<opacity> blend=<blend>
```

### `REPORT`
Emits aggregate statistics, with integer floor arithmetic:
```
REPORT total=<n>
OPACITY mean=<floor-mean> median=<lower-middle-average> p90=<nearest-rank>
OPACITY low=<opacity<2500> high=<opacity>=7500>
SIZE total=<sum> min=<min-or-0> max=<max-or-0>
ALERT oversize=<size>256>
BRUSH AIRBRUSH=<n> CHALK=<n> INK=<n> MARKER=<n> PENCIL=<n>
```
For an empty registry all numeric values are `0`. Median of an even-length sorted sample is
`(left + right) / 2`. Nearest-rank `p90` uses index `ceil(90*n/100)-1`.

### `EXIT` / `QUIT`
Terminates the loop with exit code `0`.

## Error Codes
`ERR BAD_SYNTAX`, `ERR BAD_VALUE`, `ERR BAD_KEY`, `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR UNKNOWN_CMD`. Extra arguments are syntax errors. All errors still exit `0`.

## Journal
Only successful `ADD`, `UPDATE`, and `REMOVE` operations append a pre-state snapshot.
`ROLLBACK` restores snapshots and never records itself. Re-adding a removed ID places it at
the newest position, which affects the `recent` sort.
