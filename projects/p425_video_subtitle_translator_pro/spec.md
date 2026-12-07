# Video Subtitle Translator Pro — CLI Spec

Line protocol on stdin, one command per line, `QUIT` or EOF exits 0.
Blank lines are ignored. All numbers are integers (ms, or 0..10000 basis points).
Nothing is printed for invalid input except a single `ERR <CODE>` line; exit code stays 0.

## Commands

| Command | Args | Result |
| --- | --- | --- |
| `SETUP` | `vid src dst dur_ms` | `OK SETUP vid src dst dur` |
| `ADD` | `vid idx start end text...` | `OK ADD vid idx` |
| `TRANS` | `vid idx text...` | `OK TRANS vid idx manual` |
| `AUTO` | `vid` | `OK AUTO vid n` (n cues translated) |
| `EDIT` | `vid idx start end` | `OK EDIT vid idx start end` |
| `DEL` | `vid idx` | `OK DEL vid idx` |
| `UNDO` | `vid` | `OK UNDO vid op affected` |
| `QUERY` | `vid from to` | `QUERY vid n` + cue lines |
| `RANK` | `vid k` | `RANK vid kept` + `pos idx risk chars start end` |
| `STATS` | `vid` | one `STATS` aggregate line |
| `EXPORT` | `vid fmt` | `EXPORT vid fmt n` + srt/vtt/txt payload |

`vid` is 1..16 chars of `[A-Za-z0-9_-]`. Languages: `en es fr de`. Durations 1..3600000 ms.
Cue index 0..255, at most 256 cues per video and 32 videos. Text is the remaining tokens
joined by single spaces, 1..120 printable ASCII chars, `|` forbidden.
Cue lines are `idx start end status text` with status in `raw auto manual`.

## Semantics

- `AUTO` machine-translates every `raw` cue through a deterministic rolling-hash lexicon
  lookup (`acc` starts at 7, `acc = (acc*31 + ord(ch)) % 1000009`, token = `lex[(acc+len)%12]`),
  preserving word count and joining tokens with single spaces. One undo record is pushed for
  the whole batch.
- `EDIT` retimes a cue; `end > start`, `start >= 0`, `end <= video dur`.
- `UNDO` pops the newest record of that video, removes its `after` snapshots and restores its
  `before` snapshots (bounded stack of 64 records across videos).
- Risk per cue: `chars - (dur*20)//1000`, clamped at 0, plus 5 when the cue is `raw`.
  `RANK` sorts by risk descending, then start ascending, then index ascending.
- `STATS`: `cues translated coverage_bp chars mean_ms median_ms min_start max_end risk`;
  coverage in basis points = `translated*10000//cues`, median = lower median of durations.
- `EXPORT`: `srt` numbered blocks `HH:MM:SS,mmm`, `vtt` with `WEBVTT` header and dot millis,
  `txt` one line per cue `idx [start --> end] text`. A blank line follows every srt/vtt block.

## Errors

`ARGC BAD_ID LANG NUM RANGE TEXT NO_VIDEO DUP_VIDEO DUP_INDEX NO_CUE LIMIT NO_UNDO FORMAT UNKNOWN`
