# Ultimate Drag Race — deterministic CLI engine

Straight-track head-to-head drag racing simulated on discrete ticks. All
arithmetic is exact integer arithmetic; there is no clock, no RNG and no
graphics. The engine reads commands from stdin, writes results to stdout and
exits 0 on EOF or `QUIT`.

## Commands

| Command | Form | Meaning |
| --- | --- | --- |
| INIT | `INIT <track_len>` | reset the world, set track length (10..100000) |
| CAR | `CAR <id> <accel> <top_speed> <nitro>` | register a car (accel 1..300, top 1..2000, nitro 0..5, accel <= top) |
| RACE | `RACE <id_a> <id_b>` | start a head-to-head race on the active track |
| STEP | `STEP <n>` | advance the race by up to `n` ticks (1..5000) |
| NITRO | `NITRO <id>` | spend one nitro charge: double acceleration for 3 ticks |
| UNDO | `UNDO` | roll the last successful mutating command back |
| STATE | `STATE` | print the phase and both lanes |
| RANK | `RANK <k>` | top-k cars ordered by best time then id |
| STATS | `STATS` | aggregate totals, best time, integer mean, spread |
| QUIT | `QUIT` | stop reading, exit 0 |

## Tick physics

Every tick each car still racing gains `speed = min(top_speed, speed + accel)`
and then advances `pos += speed`. An active nitro boost doubles that car's
`accel` for three ticks (the boost counter is decremented on the tick where it
is consumed). A car crosses when `pos >= track_len`; when both lanes cross on
the same tick the larger position wins, and an exact position tie falls back to
the lexicographically smaller car id. The race stops on the tick of the first
crossing, so `STEP` reports the number of ticks actually applied.

The winner records the finishing time as its best time (kept minimal across
races), gains one win and one extra nitro charge capped at 5. Both cars gain one
race start.

## Errors

Invalid input prints one `ERR <CODE>` line and keeps the engine alive. Codes:
`ERR SYNTAX` (wrong arity), `ERR ARG` (bad id or out-of-range integer),
`ERR NO_INIT` (no track configured), `ERR DUP_CAR`, `ERR NO_CAR`, `ERR FULL`,
`ERR DOMAIN`, `ERR RACE_ACTIVE`, `ERR NO_RACE`, `ERR NOT_RACING`,
`ERR NO_NITRO`, `ERR NITRO_ACTIVE`, `ERR NO_UNDO`, `ERR UNKNOWN`.

Undo depth is 64 snapshots; the oldest snapshot is discarded when the stack is
full. Failed commands never push an undo entry.
