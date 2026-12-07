# p120_lyric_analyzer (Model B)

Pure stdin/stdout symbolic lyric analyzer. Songs are registered with encoded lyric
lines (`/` between lines, `+` between words), then inspected through exact integer
statistics, filtered, ranked, updated, removed and rolled back.

## Protocol
Commands: `REGISTER`, `UPDATE`, `REMOVE`, `ROLLBACK`, `ANALYZE`, `FILTER`,
`LEADERBOARD`, `EXIT`/`QUIT`. Blank lines ignored; malformed input prints one
`ERR <CODE>` line and processing continues; the process always exits 0.

`REGISTER id= title= artist= genre= bpm= theme= lyrics=`
genres: pop rock folk rap jazz; themes: love loss hope city nature time.
Lyrics: 1..20 `/`-lines, 1..12 `+`-words per line, ASCII words with `'`.
`UPDATE id= [title=] [artist=] [genre=] [bpm=] [theme=] [lyrics=]` requires one change.
`REMOVE id=`, `ROLLBACK steps=`, `ANALYZE id=` and
`FILTER [genre=] [theme=] [min_words=] [max_words=]`,
`LEADERBOARD by=words|tone|rhyme|repeat|score top=1..20`.

All statistics use integer floor division. `tone` is 0..100 around 50; rhyme and
repeat are basis points 0..10000; score is 0..10000 derived from uniqueness,
rhyme, tone closeness and repetition. Ranking is descending then id ascending.

Errors: `SYNTAX`, `ARG`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`, `LIMIT`, `UNKNOWN`.
