# Music Blendr — symbolic mix engine

Every line is one command on stdin; output is one or more lines on stdout.
Blank lines are ignored. `QUIT` or EOF exits 0. All numbers are integers.

## Track fields
- `id`: lowercase token, 1..16 chars, letters/digits/underscore only.
- `bpm`: 40..300
- `pitch`: -24..24 semitones
- `gain`: 0..10000 basis points (10000 = 0 dB)
- `dur`: 100..3600000 milliseconds

## Commands
- `LOAD <id> <bpm> <pitch> <gain> <dur>` → `OK LOAD <id> <score>`
- `SET <id> <field> <value>` → `OK SET <id> <field> <value>`
- `DEL <id>` → `OK DEL <id>`
- `BLEND <out> <a> <b> <fade_ms>` → `OK BLEND <out> <bpm> <gain> <dur>`
  - bpm = (a.bpm*a.dur + b.bpm*b.dur) // (a.dur+b.dur)
  - gain = (a.gain*a.dur + b.gain*b.dur) // (a.dur+b.dur)
  - dur = a.dur + b.dur - fade_ms (clamped to >= 100)
  - pitch = a.pitch (source A leads)
- `LIST <lo_bpm> <hi_bpm>` → `LIST <n>` + `<id> <bpm> <pitch> <gain> <dur>`, id ascending
- `RANK <k>` → `RANK <n>` + `<id> <score>`, score desc then id asc
- `STATS` → `STATS count=<n> dur=<t> mean_bpm=<m> median_bpm=<md> max_gain=<id>:<gain>`
- `UNDO [steps]` → `OK UNDO <steps>` (default 1, max 32)

## Score
`score = (gain * dur) // 10000 + bpm * 2 + abs(pitch) * 3`

## Errors (exit code stays 0)
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR UNKNOWN`, `ERR LIMIT`, `ERR NOHIST`, `ERR EMPTY`.

Capacity: 200 tracks. History holds at most 64 inverse records.
