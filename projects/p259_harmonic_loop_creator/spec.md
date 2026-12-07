# Harmonic Loop Creator (p259)

Pure stdin -> stdout line protocol. Blank lines ignored. EOF or `QUIT` exits 0.
All output lines are deterministic ASCII; every failure prints one `ERR <CODE>` line and keeps exit code 0.

## State
- `bpm` in [40,300], default 120
- `shift` semitones in [0,11], default 0 (global transposition)
- ordered `steps`, at most 64. A step is `(id, root, quality, beats, velocity)`
- roots: C C# D D# E F F# G G# A A# B (index 0..11), case-insensitive input
- qualities: maj min dom7 maj7 min7 sus2 sus4 dim aug
- `id`: 1..12 chars of [A-Za-z0-9_], unique, case sensitive
- `beats` 1..16, `velocity` 1..127

## Commands
| command | success output |
|---|---|
| `TEMPO <bpm>` | `OK TEMPO <bpm>` |
| `ADD <id> <root> <quality> <beats> [velocity=100]` | `OK ADD <id> <pos>` |
| `SET <id> <beats> <velocity>` | `OK SET <id>` |
| `DEL <id>` | `OK DEL <id> <count>` |
| `MOVE <id> <pos>` | `OK MOVE <id> <pos>` |
| `TRANSPOSE <semitones>` (-24..24) | `OK TRANSPOSE <shift>` |
| `UNDO` | `OK UNDO <depth>` |
| `LIST <lo> <hi>` | `LIST <n>` + `<pos> <id> <ROOT> <quality> <beats> <velocity>` lines + `END` |
| `RANK <k>` | `RANK <n>` + `<pos> <id> <score>` lines + `END` |
| `STATS` | single `STATS ...` line |

`UNDO` reverts the last of TEMPO/ADD/SET/DEL/MOVE/TRANSPOSE (stack depth 64).
`TRANSPOSE` adds semitones to a global shift, normalised into 0..11; LIST prints the shifted root.

## Tension score
For interval set S of a quality: `score = 4*|S| + 3*tritones + 2*(S_last-S_first) - seconds + (root*7)%5`,
where tritones counts pairs whose distance is 6 mod 12 and seconds counts adjacent gaps <= 2.
`RANK k` sorts by score descending, then id ascending lexicographically (byte order), and prints at most k rows.

## STATS line
`STATS count=<n> beats=<sum> ms=<beats*60000//bpm> mean_beats=<sum//n> median_beats=<mid> mean_vel=<sum//n> roots=<distinct> top_quality=<q> shift=<shift>`
Empty state prints zeros, `top_quality=none`, `median_beats=0`. Median of even n is `(a+b)//2`.

## Errors
`ERR SYNTAX` unknown command / wrong arity, `ERR ARGS` malformed token, `ERR RANGE` numeric out of range,
`ERR ROOT`, `ERR QUALITY`, `ERR DUP`, `ERR NOID`, `ERR CAP`, `ERR EMPTY` (undo on empty stack).
