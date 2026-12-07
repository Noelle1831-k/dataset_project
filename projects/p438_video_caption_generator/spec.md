# Video Caption Generator — line protocol spec

stdin -> stdout, one command per line, tokens separated by whitespace.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every failure prints `ERR <CODE>` and keeps the process alive.

## Model
A video asset: `id`, audio duration in milliseconds, language tag, and an
audio clarity score in basis points (0..10000). Each video owns up to 32
non-overlapping speech segments `(startMs, endMs, text)`. Captions are
generated once per video from those segments; generation locks the asset.

## Commands
- `ADD <id> <durMs> <lang> <clarityBps>` — create asset.
  id: 1..16 chars `[A-Za-z0-9]` then `[A-Za-z0-9_]`; lang: 2..3 lowercase;
  dur: 1000..36000000; clarity: 0..10000.
  -> `OK ADD <id>`, or `ERR ID|LANG|SYNTAX|RANGE|DUP_ID|CAPACITY`.
- `SEG <id> <startMs> <endMs> <words...>` — add a caption cue source.
  Requires `0 <= start`, `end <= dur`, `end - start >= 100`, no overlap
  with any existing segment, <= 32 segments, <= 40 words, <= 200 chars.
  -> `OK SEG <id> <segCount>`, or `ERR UNKNOWN_VIDEO|STATE|SYNTAX|RANGE|
  TEXT|CAPACITY|OVERLAP`.
- `GEN <id>` — build captions. Requires >= 1 segment and not yet generated.
  For each segment the char budget is `(lenMs * 18) // 1000`; words are
  greedily wrapped. `fit = 10000` when the text fits else
  `(budget * 10000) // chatLen`; `conf = (clarity * fit) // 10000`.
  Video score is the floored mean of segment confidences.
  -> `OK GEN <id> <segs> <lines> <score>` then one
  `CUE <segIdx> <start> <end> <lineNo> <text>` per wrapped line.
- `DEL <id>` — remove asset -> `OK DEL <id>`.
- `UNDO` — restore the state before the last successful mutation.
  -> `OK UNDO <remainingDepth>` or `ERR UNDO_EMPTY`.
- `LIST <lang|*> <minScore>` — assets with that language and score >= min.
  -> `OK LIST <n>` then `VID <id> <lang> <dur> <segs> <0|1> <score>`,
  ids ascending.
- `TOP <k>` — generated assets by score desc, line count desc, id asc.
  -> `OK TOP <n>` then `RANK <pos> <id> <score> <lines>`.
- `STATS` — `OK STATS <videos> <generated> <segs> <totalDur> <meanScore>
  <medianSegMs> <overBudget> <words>`; medians are integer, lower median
  for even counts; unattributed means are 0.

## Error codes
`SYNTAX, ARG, ID, LANG, RANGE, DUP_ID, UNKNOWN_VIDEO, OVERLAP, CAPACITY,
TEXT, STATE, UNDO_EMPTY`.

All arithmetic is integer; no floats, no clocks, no randomness, no I/O
beyond stdin/stdout.
