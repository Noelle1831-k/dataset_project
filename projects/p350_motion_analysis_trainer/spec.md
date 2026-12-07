# Motion Analysis Trainer — CLI Protocol Specification

Deterministic line protocol engine. Reads commands from `stdin`, writes result lines
to `stdout`, one response block per command. Blank / whitespace-only lines are ignored.
`QUIT` or EOF terminates with exit code `0`. Every invalid command prints exactly one
`ERR <CODE>` line and never aborts the process.

## State

A session store holds at most `128` analysis records. A record is:

    id      integer, 1..100000, unique
    athlete string, 1..32 chars of [A-Za-z0-9_]
    sport   one of run, swim, jump, lift
    score   integer, 0..1000 (technique score, higher is better)
    frames  integer, 0..100000 (analyzed frame count)

Undo history is a stack of at most `64` inverse operations. When the stack is full the
oldest entry is dropped before a new one is pushed. `UNDO` pops the newest entry.

## Commands

### ADD <id> <athlete> <sport> <score> <frames>
Creates a record. On success prints `OK ADD <id>` and pushes an inverse delete.

### UPDATE <id> <score> <frames>
Replaces score and frames of an existing record. Prints `OK UPDATE <id>`.
Pushes an inverse update holding the previous score/frames.

### DEL <id>
Removes an existing record. Prints `OK DEL <id>`.
Pushes an inverse add holding the full record snapshot.

### UNDO
Reverts the most recent successful mutation. Prints `OK UNDO <id>` where `<id>` is the
record touched by the reverted operation. On an empty stack prints `ERR EMPTY_HISTORY`.
No inverse is pushed while undoing.

### QUERY <sport> <lo> <hi>
Range scan. Requires `0 <= lo <= hi <= 1000`. Prints a header `COUNT <n>` followed by
one `REC <id> <athlete> <sport> <score> <frames>` line per matching record, ordered by
score descending, then id ascending. `n` is the printed row count.

### RANK <k> [sport]
Top-K ranking, optional sport filter. Requires `k >= 1` and `k <= 128`. Prints
`TOPK <n>` (n = min(k, available)) then `RANK <pos> <id> <score> <athlete>` lines with
pos starting at 1, ordered by score descending, then id ascending.

### STATS [sport]
Aggregate report over all records or one sport:
`STATS <count> <sumFrames> <meanScore> <medianScore> <min> <max> <outliers>`
Mean and median use floor division on non-negative integers (median of an even count is
the floor of the two middle scores). `outliers` counts records with
`abs(score - meanScore) > 200`. Empty selection prints `STATS 0 0 0 0 0 0 0`.

### DRILL <sport> <budget>
0/1 knapsack drill planner over records of the given sport. Requires `0 <= budget <= 1000`.
Each record costs `frames / 100 + 1` (integer floor) units and yields `score` value.
Maximise total value; ties are broken by the smaller number of selected records, then by
preferring selections that include the smaller record id. Prints
`DRILL <value> <count> <id,id,...>` or `DRILL 0 0 -` when nothing is selectable.

### QUIT
Stops the loop with exit code `0`.

## Error codes

    ERR SYNTAX         wrong token count or a non-integer token
    ERR ARGS           malformed argument shape (e.g. empty athlete token layout)
    ERR RANGE          integer outside its documented range, or lo > hi
    ERR SPORT          unknown sport token
    ERR ID_RANGE       id outside 1..100000
    ERR DUP_ID         ADD with an id already present
    ERR NOT_FOUND      UPDATE/DEL of an absent id
    ERR STATE          store capacity (128) exceeded
    ERR EMPTY_HISTORY  UNDO with no recorded mutation
    ERR UNKNOWN_CMD    unrecognised command word
