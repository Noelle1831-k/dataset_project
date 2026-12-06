# Lyric Analyzer Protocol

Input is a line-oriented stdin stream. Blank lines are ignored. Commands are case-insensitive.
Lyric tokens are ASCII words, lowercased, with non-alphanumeric edge punctuation removed.

## Commands
- `CREATE <song_id> <genre>` -> `OK CREATE <id> <genre>`
- `ADD <song_id> <words...>` -> `OK ADD <id> <line_no> <word_count>`
- `SET <song_id> <line_no> <words...>` -> `OK SET <id> <line_no> <word_count>`
- `DEL <song_id> <line_no>` -> `OK DEL <id> <line_no> <remaining_lines>`
- `UNDO` -> `OK UNDO <TYPE> <id>` (LIFO, restores exact prior state)
- `SHOW <song_id> [keyword]` -> `SONG id genre total`, filtered `LINE n text`, `END shown total`
- `REPORT <song_id> <K>` -> summary lines, sentiment, rhyme scheme, and top K words.

## Report fields
`LINES`, `WORDS`, `UNIQUE`, `AVG` (floor), `MEDIAN` (lower-middle floor for even counts), `LONGEST`, `SENTIMENT`, `TONE`, `RHYME`, `TOP emitted`, `WORD rank word count`, `END`.

Errors print one `ERR <CODE>` line and never mutate state: `ARGS`, `CMD`, `ID`, `EXISTS`, `NO_SONG`, `LINE`, `RANGE`, `TEXT`, `LIMIT`, `EMPTY_HISTORY`.
Capacities: 100 songs, 128 lines/song, 64 words/line, 1024 bytes/line, K in 1..20.
