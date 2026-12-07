# Office Meeting Minutes Recorder

Line protocol over stdin/stdout. Blank lines are ignored and `QUIT` or EOF exits 0.
Tokens are whitespace separated. Invalid operations print `ERR <CODE>` and never terminate the session.

## Commands

- `SET <id> <date> <title>` — create or update a meeting. `date` is 1..99999999.
- `JOIN <id> <name> <role> <weight>` — add a unique attendee, weight 1..9, to an open meeting.
- `NOTE <id> <topic> <minutes> <duration>` — add a unique discussion note, both values 1..600.
- `CLOSE <id>` — close an open meeting and report its score.
- `LIST <OPEN|CLOSED|ALL>` — list meetings by descending date, then ascending id.
- `TOP <k>` — rank meetings by score descending, then date ascending, then id.
- `STATS <from> <to>` — aggregate inclusive date range.
- `UNDO` — restore the state before the last successful mutation.

Score = attendee weight sum * 100 + note minutes sum * 10 + note duration sum.
Statistics are `count closed attendees notes minutes mean_score`, using floor division.

Codes: `ARGS`, `UNKNOWN`, `NUM`, `RANGE`, `ID`, `WORD`, `NOT_FOUND`, `CLOSED`,
`DUPLICATE`, `CAPACITY`, `SCOPE`, `EMPTY_HISTORY`.
