# Cross Country Challenge — Model-B CLI Spec

Deterministic off-road rally garage engine. Pure `stdin` -> `stdout`, no clock,
no RNG, integer arithmetic only. Blank lines are ignored. `EXIT` / `QUIT` / EOF
end the session with exit code 0. Every malformed command prints one `ERR <CODE>`
line and the session continues.

## Commands

### REGISTER <vid> <class> <power> <grip> <durability>
`vid` 1..12 chars, starts with a letter, then letters/digits/`_`.
`class` in `buggy|truck|rally`. `power|grip|durability` are integers 0..100.
`OK REGISTER vid=<vid> class=<class> power=<p> grip=<g> durability=<d>`
Errors: `ERR SYNTAX`, `ERR ARG` (bad range/class/id), `ERR DUP` (id exists),
`ERR LIMIT` (more than 200 rigs).

### TUNE <vid> <power_delta> <grip_delta>
Deltas are integers -50..50; results clamp to 0..100 (durability is fixed).
`OK TUNE vid=<vid> power=<p> grip=<g>`
Errors: `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`.

### RUN <vid> <stage>
`stage` in `mud|rock|sand|snow|gravel`. Terrain applies basis-point modifiers
(0..10000) to power and grip, then:

```
score = 2 * eff_power + eff_grip + durability // 5
time  = 1000000 // (score + 100) + 100
time += 50 when durability < 40      # fragile chassis penalty
```

`OK RUN vid=<vid> stage=<stage> time=<t> best=<0|1>`
`best=1` when this run improved the rig's best time on that stage.
Errors: `ERR SYNTAX`, `ERR ARG` (unknown stage), `ERR NOT_FOUND`.

### STATE <vid>
```
VEHICLE vid=<vid> class=<c> power=<p> grip=<g> durability=<d>
BEST stage=<stage> time=<t>          # one line per raced stage, stage order
TOTAL races=<n> best_time=<t>
```
Errors: `ERR SYNTAX`, `ERR NOT_FOUND`.

### BOARD <stage> <k>
Top `k` (1..20) results for the stage, ordered by `time asc, seq asc, vid asc`.
```
BOARD stage=<stage> k=<k>
RANK <r> vid=<vid> time=<t>
BOARD END n=<count>
```
Errors: `ERR SYNTAX`, `ERR ARG`.

### FILTER <class> <max_time>
`class` in `all|buggy|truck|rally`, `max_time` 0..1000000.
Ordered by `time asc, vid asc, stage asc, seq asc`.
```
FILTER class=<class> max_time=<max_time>
HIT vid=<vid> stage=<stage> time=<t>
FILTER END n=<count>
```
Errors: `ERR SYNTAX`, `ERR ARG`.

### ROLLBACK <n>
`n` 1..1000. Reverts `min(n, journal)` mutations. Journal empty -> `ERR EMPTY`.
`OK ROLLBACK reverted=<r> journal=<remaining>`

### REPORT
```
STATS rigs=<r> results=<m> mean=<a> median=<b> p90=<c> spread=<d> outliers=<o>
BEST stage=<stage> vid=<vid> time=<t>      # one line per stage, stage order
```
`outliers` counts results with `time * 100 > mean * 150`. `spread = p90 - p10`.
`ERR EMPTY` when no results exist.

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR DUP`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR LIMIT`.

## Constants
Max rigs 200, max results 800, journal capacity 400 (when full the oldest entry
is discarded and becomes non-revertible).
