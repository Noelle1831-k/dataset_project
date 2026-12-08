# Batch Image Resizer — Model-B Spec

## Protocol
One command per line on stdin; output one line per non-blank command on stdout.
Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminate with status 0.
Commands are case-insensitive; image IDs are case-sensitive ASCII tokens.

## Commands
- `REGISTER <id> <width> <height> <JPEG|PNG|GIF> <FIT|CROP|STRETCH>` creates an image job.
- `RESIZE <id> <target_w> <target_h>` applies the stored mode and records output dimensions.
- `REMOVE <id>` deletes an image job.
- `ROLLBACK <n>` restores the state before the last n successful mutations.
- `FILTER <ANY|JPEG|PNG|GIF> <min_w> <min_h>` lists matching jobs by area desc, id asc.
- `LEADERBOARD <k>` reports the top k jobs by effective area, id asc on ties.
- `REPORT` emits count, resize count, total pixels, mean, median, p90 and outlier count.

## Resize rules
`STRETCH` uses exact target dimensions. `CROP` also emits exact target dimensions.
`FIT` computes an integer scale in basis points:
`scale=min(tw*10000//w, th*10000//h)`, then both sides use `side*scale//10000`,
clamped to at least one. All arithmetic is signed 64-bit integer arithmetic.

## Errors
Malformed commands return `ERR BAD_SYNTAX`; invalid values `ERR BAD_ARG`;
duplicate IDs `ERR DUP_ID`; missing IDs `ERR NOT_FOUND`; excessive rollback
`ERR RANGE`; unknown verbs `ERR UNKNOWN_CMD`. Errors never change state and
never use a non-zero exit code. Bounds: dimensions 1..20000, filter minima
0..20000, rollback 0..512, leaderboard k 1..100, ID length 1..24.
