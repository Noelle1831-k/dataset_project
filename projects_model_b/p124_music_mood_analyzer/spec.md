# Music Mood Analyzer — Model-B Specification

## Purpose
A symbolic, deterministic command engine that ingests track metadata (tempo, key,
instrumentation density, harmonic tension) and derives a mood profile using pure
integer arithmetic. No audio is decoded; all features arrive as scaled integers.

## Protocol
- One command per line on stdin, one output line per command on stdout.
- Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminate with status 0.
- All arithmetic is exact integer arithmetic. Basis points range 0..10000.
- Parsing is `key=value` pairs after the verb; values must be integers or a single
  canonical token. Unknown keys, missing keys, duplicate keys and out-of-range
  numbers produce `ERR <CODE>` and never mutate state.

## Feature space
| Key   | Meaning                     | Range     |
|-------|-----------------------------|-----------|
| id    | track identifier (token)    | 1..24 chars, alnum + `_` |
| tempo | beats per minute scaled x10 | 200..3000 |
| key   | canonical key token         | C, D, E, F, G, A, B (upper) |
| instr | instrumentation density bp  | 0..10000  |
| harm  | harmonic tension bp         | 0..10000  |
| loud  | loudness bp                 | 0..10000  |

## Mood model (integer only)
```
energy   = (tempo * 100 // 300)                     # 0..1000
warmth   = (10000 - harm)
valence  = (energy * 6 + warmth * 4) // 10          # 0..10000-ish
calmness = (10000 - instr) // 2 + (10000 - loud) // 2
happiness= (valence + warmth) // 2
descriptor:
  energy >= 700 and instr >= 5000  -> ENERGETIC
  else calmness >= 7000            -> CALM
  else happiness >= 5500           -> HAPPY
  else valence < 3500              -> SAD
  else                             -> BALANCED
moodScore = (energy + calmness + happiness) // 3     # 0..10000
```
`descriptor` is a canonical uppercase token. All comparisons use the exact integers
above, so `<`, `<=`, `==` sweeps are stable across languages.

## Commands
### REGISTER id=.. tempo=.. key=.. instr=.. harm=.. loud=..
Creates a new track. `id` must be unique. On success:
`OK REGISTER <id> <descriptor> score=<moodScore>`

### UPDATE id=.. [tempo=..] [key=..] [instr=..] [harm=..] [loud=..]
At least one mutable field required. Recomputes the profile.
`OK UPDATE <id> <descriptor> score=<moodScore>`

### REMOVE id=..
Deletes a track, pushing a journal entry.
`OK REMOVE <id>`

### ROLLBACK [steps=..]
Replays the journal backwards up to `steps` (default 1, range 1..64). Restores
entity snapshots and removals. When the journal is exhausted the rollback stops
early and reports how many entries were actually applied.
`OK ROLLBACK applied=<n> remaining=<journalLen>`

### FILTER [descriptor=..] [minScore=..] [maxScore=..] [key=..]
Predicate scan over live tracks. Outputs the match count then one line per track
ordered by id ascending: `MATCH <id> <descriptor> score=<moodScore>`.
`OK FILTER count=<n>` is the first line.

### LEADERBOARD [top=..] [metric=score|energy|calm]
Top-K ranking. Multi-key tie-break: metric descending, then moodScore descending,
then id ascending. `top` defaults to 3, range 1..32.
`RANK <pos> <id> <metric>=<value> score=<moodScore>`, terminated by
`OK LEADERBOARD returned=<n> total=<liveCount>`.

### INSPECT id=..
Detailed single-track dump:
```
TRACK <id> key=<key> tempo=<tempo> instr=<instr> harm=<harm> loud=<loud>
PROFILE descriptor=<descriptor> energy=<e> calmness=<c> happiness=<h> valence=<v> score=<s>
OK INSPECT <id>
```

### REPORT [bucket=descriptor|key]
Aggregate rollup. Emits per-bucket counts, mean score using non-negative floor
division, and the global median score (lower median for even counts).
`BUCKET <name> count=<n> mean=<m>` lines then
`TOTAL <n> mean=<m> median=<median>` then `OK REPORT buckets=<k>`

### EXIT / QUIT
`BYE` then process exits 0.

## Error codes
`ERR SYNTAX` malformed verb/arity · `ERR ARG` bad or out-of-range value ·
`ERR DUP` duplicate id · `ERR NOT_FOUND` unknown id · `ERR EMPTY` empty journal or
empty registry where a non-empty one is required · `ERR LIMIT` capacity exceeded.

Capacity is 256 live tracks; the journal keeps at most 512 entries.
