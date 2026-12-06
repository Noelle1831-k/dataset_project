# p121_lyrics_analyzer — Lyrics Analyzer Engine

Deterministic, line-oriented lyrics corpus analyzer. Pure `stdin` -> `stdout`.
Each input line is one command; blank lines are ignored; `QUIT` or EOF exits 0.
Every rejected command prints exactly one `ERR <CODE>` line and execution continues.

## Vocabulary and normalization

* Lyrics are supplied as ONE whitespace-free token: `_` separates words, `/`
  separates lyric lines. `LOAD s1 Golden love_love/light_and_fire` is two lines.
* A raw word token is lowercased and stripped to the characters `a-z 0-9 '`.
  Tokens that normalize to the empty string are dropped (they do not count as
  words). A line whose tokens are all dropped is dropped entirely.
* A song is valid only if at least one normalized word survives.
* `words` = number of surviving word tokens. `lines` = surviving lyric lines.
* `letters` = number of `a-z` characters in a normalized word.

## Sentiment, theme, rhyme

Lexicon (exact normalized match, applied per word):

* positive (`+2` each): `love light sun gold heart dream free fire rise home sing grace hope warm bright sweet shine alive young true`
* negative (`-2` each): `cold dark rain pain tear lost dead fear break alone shadow fall scream hate grey empty ghost blade burn torn`

Punctuation is discarded during normalization and does not affect scoring.
`sent` is the integer sum of lexicon weights. `posHits`/`negHits` count matches.

Theme: `HOPE` if `posHits > negHits`; `MELANCHOLY` if `negHits > posHits`;
`BALANCE` if equal and positive; `NEUTRAL` otherwise.

Rhyme scheme: for each surviving line take its last word, keep only `a-z`,
rhyme key = last two letters (or the whole key when shorter). Assign labels
`A`, `B`, `C`, ... in order of first appearance; the scheme is the concatenation
of those labels, e.g. `AABB` or `ABAB`. At most 24 lines are considered.

Derived integers (no floating point anywhere):

* `avg = (letters * 100) // words` (hundredths of a letter, floor).
* `uniq_bp = (uniq * 10000) // words`.
* `longest` = normalized word with most letters; ties -> lexicographically smaller.
* `top` = most frequent normalized word; ties -> lexicographically smaller.

## Commands

Capacity: at most 12 live songs, 200 words per song, 40 title characters,
16 undo snapshots. Violations answer `ERR RANGE`. Identifier rules: 1..16
characters, `[A-Za-z0-9_]`, first character a letter.

| Command | Arity | Success output | Errors |
|---|---|---|---|
| `LOAD id title lyrics` | 4 | `OK LOAD <id> <words>` | `ERR ARGS`, `ERR ID`, `ERR DUP`, `ERR EMPTY`, `ERR RANGE` |
| `APPEND id lyrics` | 3 | `OK APPEND <id> <words>` | `ERR ARGS`, `ERR NOTFOUND`, `ERR EMPTY`, `ERR RANGE` |
| `UPDATE id title lyrics` | 4 | `OK UPDATE <id> <words>` | `ERR ARGS`, `ERR ID`, `ERR NOTFOUND`, `ERR EMPTY`, `ERR RANGE` |
| `DELETE id` | 2 | `OK DEL <id>` | `ERR ARGS`, `ERR ID`, `ERR NOTFOUND` |
| `UNDO [k]` | 1-2 | `OK UNDO <k> <left>` | `ERR ARGS`, `ERR NUM`, `ERR UNDO` |
| `LIST min max` | 3 | rows `LIST <id> <words> <sent>` or `LIST EMPTY` | `ERR ARGS`, `ERR NUM`, `ERR RANGE` |
| `STATS id` | 2 | `STAT ...` (below) | `ERR ARGS`, `ERR ID`, `ERR NOTFOUND` |
| `TOP id k` | 3 | rows `TOP <pos> <word> <count>` | `ERR ARGS`, `ERR ID`, `ERR NOTFOUND`, `ERR NUM` |
| `RANK k` | 2 | rows `RANK <pos> <id> <sent> <uniq_bp>` | `ERR ARGS`, `ERR NUM` |

`STATS` line format, all fields space separated:

```
STAT <id> words=<n> lines=<n> uniq=<n> avg=<bp> longest=<w> top=<w> sent=<s> theme=<T> rhyme=<scheme>
```

`TOP` prints up to `k` words ordered by count desc then word asc; `k` must be
`>= 1`, and is clamped to the number of distinct words. `RANK` order is
`sent` desc, `uniq_bp` desc, `id` asc; `k >= 1` clamped to the song count.

`LIST` keeps songs whose `words` satisfy `min <= words <= max` (inclusive) and
orders them by `words` desc, then `id` asc. `min > max` → `ERR RANGE`.

Every successful `LOAD`, `APPEND`, `UPDATE`, `DELETE` pushes one undo snapshot
before mutating; a snapshot captures the whole corpus. `UNDO` without `k`
undoes one step; `k` must be `1..16` and no larger than the snapshot count,
otherwise `ERR UNDO`. `UNDO` prints the number of snapshots still available.

Unknown commands → `ERR CMD`. Errors never terminate the process and never
change state.
