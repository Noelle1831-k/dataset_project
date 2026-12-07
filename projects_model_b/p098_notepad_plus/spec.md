# Notepad Plus — Model-B line protocol

## Protocol
The engine reads UTF-8 lines from stdin and writes one or more lines to stdout.
Blank lines are ignored. Each command is a verb followed by `key=value` fields.
`EXIT` or `QUIT` stops with status code 0. Invalid requests always print a single
`ERR <CODE>` line and keep the process alive.

## Documents
`CREATE id=<id> title=<title> theme=<theme> [text=<encoded>] [status=<state>]`
creates a document. IDs are 1..12 ASCII alphanumerics/underscores beginning with
a letter. Titles are 1..24 ASCII alphanumerics/underscores/hyphens. Themes are
`light`, `dark`, `solar`, or `mono`. Status is `active` (default) or `archived`.
Encoded content uses `_` for a space and `~` for a newline, and is limited to 240
decoded characters.

`EDIT id=<id> mode=<mode> ...` mutates one document. Modes:
- `append text=<encoded>` — add to the end
- `prepend text=<encoded>` — add to the beginning
- `insert pos=<n> text=<encoded>` — insert at 0..chars
- `replace find=<encoded> with=<encoded>` — first occurrence only
- `delete count=<n>` — remove 1..chars characters from the end
- `archive` / `unarchive` — change lifecycle status
Every successful edit increments ` rev`. Archived documents reject content edits.

`UNDO id=<id> [steps=<n>]` replays prior edit snapshots (default 1, max 20).
`REMOVE id=<id>` permanently deletes the document and its history.
`SEARCH [query=<encoded>] [theme=<theme>] [status=<state>]
[sort=id|chars|words|score|revision] [order=asc|desc] [limit=<1..50>]`
returns matching documents. Query matches title or content, case-insensitively.
Ties always break by ascending id. Default limit is 10.
`REPORT [id=<id>]` emits global integer rollups (mean, lower median, p90) or
one document's counters.
`LEADERBOARD [metric=score|chars|words|revision] [theme=<theme>]
[limit=<1..20>]` ranks documents descending, with ascending-id tie breaks.

## Scoring and formats
`words` counts whitespace-separated runs. `chars` counts every decoded character.
`score = chars + 4*words + 2*revision`. All arithmetic is integer.

Canonical success lines:
```
OK CREATE id=<id> rev=<n> chars=<n> words=<n>
OK EDIT id=<id> mode=<mode> rev=<n> chars=<n> words=<n> score=<n>
OK UNDO id=<id> rev=<n> chars=<n> words=<n> score=<n>
OK REMOVE id=<id>
OK SEARCH count=<n> shown=<n>
DOC id=<id> title=<t> theme=<t> status=<s> rev=<n> chars=<n> words=<n> score=<n>
OK REPORT docs=<n> active=<n> archived=<n> chars=<n> words=<n> mean=<n> median=<n> p90=<n> top=<id>
OK REPORT id=<id> chars=<n> words=<n> lines=<n> score=<n> rev=<n> history=<n>
OK LEADERBOARD count=<n>
RANK rank=<n> id=<id> value=<n>
```

Error codes are `SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `DOMAIN`, `RANGE`,
`ARCHIVED`, `NO_MATCH`, and `EMPTY`. The global report of an empty registry is
valid and prints `top=-`.
