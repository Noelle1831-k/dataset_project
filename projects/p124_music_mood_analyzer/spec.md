# Music Mood Analyzer (p124)

Deterministic symbolic metadata / feature-vector engine. Every track is described by
integer audio features and mapped to a mood via pure integer scoring.

## Track model
id: non-empty token (<= 24 chars, no spaces)
tempo: integer BPM 30..300
energy: integer 0..100
valence: integer 0..100
acoustic: integer 0..100

## Mood scoring (all integer, non-negative, floor division)
```
tempo_scaled = (tempo - 30) * 100 // 270          # 0..100
air = 100 - acoustic                              # 0..100
score = (energy * 6 + valence * 2 + tempo_scaled + air * 2) // 5   # 0..220
```
Mood bucket by score & thresholds (checked in order):
- `euphoric`  score >= 145 and energy >= 80
- `energetic` score >= 145
- `happy`     score >= 105 and valence >= 60
- `calm`      score >= 105
- `melancholic` score >= 60 and valence <= 35
- `mellow`    score >= 60
- `tense`     otherwise

## Commands
- `ADD <id> <tempo> <energy> <valence> <acoustic>` -> `OK ADD <id> <mood> <score>`; duplicate id -> `ERR DUP_ID`
- `SET <id> <tempo> <energy> <valence> <acoustic>` -> `OK SET <id> <mood> <score>`; unknown -> `ERR NO_ID`
- `DEL <id>` -> `OK DEL <id>`; unknown -> `ERR NO_ID`
- `UNDO` -> `OK UNDO <command>` restores prior state (stack LIFO, unlimited); empty -> `ERR EMPTY_HISTORY`
- `SHOW <id>` -> `OK SHOW <id> <tempo> <energy> <valence> <acoustic> <mood> <score>`; unknown -> `ERR NO_ID`
- `LIST [mood]` -> `OK LIST <count>` then one line per track `<id> <mood> <score>` ascending id; optional mood filter
- `RANK <k> [mood]` -> `OK RANK <n>` then `<pos> <id> <score>` by score desc, then id asc; n = min(k, count)
- `STAT` -> `OK STAT <count> <mean_score> <max_score> <min_score> <euphoric_count> <calm_count> <energetic_count>` (mean = floor over non-negative sum)
- `HELP` -> `OK HELP <command_count>` then command names one per line
- `QUIT` -> `OK BYE` and exit 0; EOF -> silent exit 0; blank lines ignored.

## Errors
All errors print `ERR <CODE>` and continue, exit code stays 0.
Codes: `ERR SYNTAX`, `ERR ARG_COUNT`, `ERR BAD_ID`, `ERR BAD_INT`, `ERR RANGE`, `ERR DUP_ID`, `ERR NO_ID`, `ERR EMPTY_HISTORY`, `ERR BAD_K`, `ERR BAD_MOOD`, `ERR UNKNOWN_CMD`.
Order of checks: CLI shape (ARG_COUNT) -> id validity (BAD_ID) -> integer parse (BAD_INT) ->
domain range (RANGE) -> existence (NO_ID / DUP_ID).

## History semantics
ADD / SET / DEL push a snapshot of the affected track (present or absent pre-image).
UNDO pops one entry, restores exactly that pre-image, and prints `OK UNDO <op> <id>`.
UNDO does not push itself, so successive UNDOs walk strictly backwards in time.
