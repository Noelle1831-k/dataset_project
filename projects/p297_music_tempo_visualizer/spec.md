# Music Tempo Visualizer — CLI Specification

Pure stdin -> stdout, one command per line, blank lines ignored. `QUIT` or EOF exits 0.
All numbers are integers. Invalid input prints `ERR <CODE>` and the session continues.

## State
A track has: `id`, `base` bpm (40..240), and a list of tempo samples `(ms, bpm)`.
Samples are strictly increasing in `ms` (first sample may start at any non-negative ms).
Sample bpm range: 20..300. Undo history holds at most 200 inverse actions (oldest dropped).

Track ids: 1..16 chars, first char a letter, rest letters/digits/underscore.

## Commands

### LOAD <id> <base>
Create an empty track. `E_ARG` for malformed id/base; `E_EXISTS` if the id exists.
Output: `OK LOAD <id> <base>`

### SAMPLE <track> <ms> <bpm>
Append a sample at `ms`; `ms` must exceed the last existing sample ms (0 if none).
`E_NOENT` unknown track, `E_ARG` bad ms/bpm, `E_ORDER` ms not strictly greater.
Output: `OK SAMPLE <track> <ms> <bpm>`

### SET <track> <ms> <bpm>
Change the bpm of an existing sample. `E_NOENT`, `E_ARG`, `E_MISS` when no sample at ms.
Output: `OK SET <track> <ms> <bpm>`

### DEL <track> <ms>
Remove an existing sample. `E_NOENT`, `E_ARG`, `E_MISS`.
Output: `OK DEL <track> <ms>`

### QUERY <track> <t0> <t1>
Inclusive range scan over samples with `t0 <= ms <= t1` (`t0 <= t1` required, else `E_RANGE`).
`E_NOENT`, `E_ARG`. Empty result is a valid answer.
Output: `RANGE <id> <count> <avg> <min> <max> <median> <first> <last>`
Empty: avg/min/max/median = 0, first/last = -1.

### STATS <track>
Aggregates over all samples (sorted by ms).
Output: `STATS <id> <n> <base> <min> <max> <avg> <median> <spread> <delta> <dev> <peak_ms>`
- `avg` = floor(sum bpm / n); `median` = lower median (sorted index n/2) for even n
- `spread` = max - min; `delta` = sum of |bpm[i] - bpm[i-1]| over consecutive samples
- `dev` = sum of |bpm - base|; `peak_ms` = smallest ms attaining max bpm
- empty track: all metrics 0 except base, `peak_ms` = -1

### RANK <k>
Rank all tracks by `delta` descending, then `avg` descending, then id lexicographically ascending.
`k` in 1..1000 else `E_K`. Output header `RANK <k> <shown>` then `#<pos> <id> <delta> <avg> <n>` per line.
Tracks without samples have delta 0 and avg = base.

### UNDO
Restore state before the last successful LOAD/SAMPLE/SET/DEL. `E_UNDO` when history empty.
Output: `OK UNDO <COMMAND_LABEL>`

## Error codes
`E_ARG`, `E_CMD`, `E_EXISTS`, `E_NOENT`, `E_ORDER`, `E_MISS`, `E_RANGE`, `E_K`, `E_UNDO`.
