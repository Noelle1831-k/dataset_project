# Board Game Timer Assistant

A deterministic stdin/stdout clock engine for a tabletop game. Every command is one line;
blank lines are ignored; `QUIT` or EOF ends the process with exit code 0.

## State

`INIT n base_ms inc_ms alert_ms` creates `n` players (1..12) named `Player1..PlayerN`.
All clocks start at `base_ms`; per-turn increment is `inc_ms`; low-time alert threshold is
`alert_ms`. `active` is a zero-based index internally and one-based in reports.

| Command | Meaning | Successful output |
|---|---|---|
| `NAME id name` | rename player, ASCII token, 1..16 chars | `OK NAME <id> <name>` |
| `TICK ms` | consume time from active clock (clamped to zero) | `OK TICK <id> <consumed> <remaining> <alert>` |
| `PAUSE` | freeze ticking | `OK PAUSE` |
| `RESUME` | unfreeze ticking | `OK RESUME` |
| `NEXT` | add increment to outgoing clock and rotate active player | `OK NEXT <out> <in> <remaining>` |
| `UNDO` | restore the state before the most recent mutation | `OK UNDO <label>` |
| `STATUS` | one-line active-player report | `STATUS <n> <id> <name> <remaining> <paused> <alerts> <undo>` |
| `RANK` | all players by remaining desc, used asc, id asc | `RANK <n> <id> <remaining> <used> ...` |
| `STATS` | integer aggregate report and leader | `STATS <sum_rem> <sum_used> <mean_rem> <median_rem> <max_rem> <min_rem> <low_count> <leader>` |

`TICK` reports the final flag as `1` only when the tick crosses from above `alert_ms` to
at-or-below it; repeated ticks below the threshold report `0`. Zero-length ticks are accepted.
`NEXT` is rejected while paused. `UNDO` is a full-state rollback and cannot undo `INIT`
(initialization clears the stack).

## Errors

All errors are printed as `ERR <CODE>` on stdout and still exit 0. Codes include
`NO_INIT`, `ARGS`, `BAD_INT`, `RANGE`, `BAD_NAME`, `NO_PLAYER`, `PAUSED`,
`ALREADY_PAUSED`, `NOT_PAUSED`, `TIME_UP`, `NO_UNDO`, `UNKNOWN`.

Bounds: `n=1..12`, `base_ms=1..86400000`, `inc_ms=0..600000`, `alert_ms=0..base_ms`,
`TICK ms=0..86400000`. The median is the exact integer floor of the mean of the two middle
values for an even player count. Arithmetic is integer-only apart from floor division on
non-negative values.
