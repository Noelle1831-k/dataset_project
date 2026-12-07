# Physics Simulations - Model B CLI

Integer-only 1-D body simulator. Every command is one stdin line; output is
canonical `key=value` text. Blank lines are ignored, `EXIT`/`QUIT`/EOF stop
with status 0. Invalid input prints `ERR <CODE>` and processing continues.

## Units and bounds

Mass is grams (1..10000), position millimetres (-1000000..1000000), velocity
mm/s (-100000..100000), charge millicoulombs (-1000..1000). Identifiers are
1..32 alphanumeric/underscore characters. Capacity is 256 bodies and history
holds at most 64 snapshots.

## Commands

- `REGISTER id=<id> mass=<g> x=<mm> v=<mm/s> q=<mC>`
  Creates a body: `OK REGISTER id=<id> mass=<g> x=<mm> v=<mm/s> q=<mC>`.
- `UPDATE id=<id> [mass=..] [x=..] [v=..] [q=..]`
  Changes at least one physical field and echoes the body.
- `REMOVE id=<id>` deletes the body: `OK REMOVE id=<id>`.
- `STEP ticks=<1..1000> [g=< -1000..1000 >]`
  Applies constant acceleration: `v += g*ticks`, then
  `x += v0*ticks + g*ticks*(ticks+1)/2`.
  Output: `OK STEP ticks=<n> g=<n> bodies=<n> time=<total>`.
- `ROLLBACK n=<1..64>` restores the state before the nth latest mutation.
  Output: `OK ROLLBACK n=<n> bodies=<n> time=<total> rev=<remaining>`.
- `FILTER [mass_min=..] [mass_max=..] [x_min=..] [x_max=..] [v_min=..]
  [v_max=..] [q_min=..] [q_max=..] [sort=id|mass|x|v|ke] [desc=0|1]
  [limit=0..256]`
  Header `FILTER matched=<n> returned=<n>`, then `ITEM` rows sorted by the
  requested key with ascending `id` as the final tie-break.
- `REPORT [id=<id>]` reports all bodies, or exactly one as a `BODY` row.
  Aggregate row:
  `REPORT bodies=<n> steps=<n> time=<n> mass=<n> momentum=<n> energy=<n>
  mean=<n> median=<n> p90=<n> outliers=<n>`.
- `EXIT` or `QUIT`: stop.

`ke = mass*v*v/1000`, floored. Median is the exact integer middle (even
counts floor the average of the two middles). P90 uses nearest rank
`ceil(0.9*n)-1`. An outlier has `ke > 2*mean`.

## Errors

`ERR SYNTAX` malformed assignment, `ERR ARG` missing/duplicate/unknown/out-of-
range argument, `ERR UNKNOWN_CMD` unsupported verb, `ERR DUP_ID` duplicate
body, `ERR NOT_FOUND` absent body, `ERR CAPACITY` full registry,
`ERR RANGE` step would leave the safe integer state, `ERR JOURNAL_EMPTY` too
few snapshots. Errors never change state and always exit 0.
