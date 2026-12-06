# CodeSnipper — CLI Specification

Line protocol on stdin, one command per line, results on stdout. Blank lines are
ignored; `QUIT` or EOF terminates with exit code 0. Every failure prints a single
`ERR <CODE>` line and never aborts the session.

## Encoding

* `body` is the free-text tail in which `~` denotes a newline. 1..40 lines, 0..400 chars.
* The `title` token is a single word: `_` renders as a space in output (max 32 chars).
* `tags` is `-` (no tags) or a comma separated list of 1..8 lowercase tags.
* Titles are the trailing free-text field and may contain spaces.

## Languages

`py js cpp c go rs java sh`

## Commands

| Command | Success output |
| --- | --- |
| `ADD <id> <lang> <tags> <title> <body...>` | `OK ADD <id> <lines>` |
| `UPDATE <id> <lang\|tags\|body\|title> <value...>` | `OK UPDATE <id> <field>` |
| `DEL <id>` | `OK DEL <id>` |
| `UNDO [n]` | `OK UNDO <applied> <history_left>` |
| `LIST <lang\|*>` | `OK LIST <count>` then `<id>\|<lang>\|<lines>\|<tags>\|<title>` |
| `SEARCH <term>` | `OK SEARCH <count>` then `<id>\|<lang>\|<title>` |
| `STATS` | `OK STATS` then `<key>\|<value>` report lines |
| `RANK <k> <lines\|tags\|score>` | `OK RANK <count>` then `<pos>\|<id>\|<value>` |
| `FMT <id> <width> <plain\|hl>` | `OK FMT <id> <outlines>` then `<n>\|<text>` |

## Error codes

`ERR SYNTAX`, `ERR ID`, `ERR LANG`, `ERR TAGS`, `ERR BODY`, `ERR TITLE`,
`ERR DUP_ID`, `ERR NO_ID`, `ERR FIELD`, `ERR VALUE`, `ERR ARG`, `ERR FULL`,
`ERR EMPTY`, `ERR UNKNOWN`

## Determinism rules

* Ranking compares the primary value descending, then id ascending (lexicographic).
* `score = lines*10 + tag_count*4 + body_chars//8`, computed with integers only.
* `STATS` mean and median use floor division on non-negative values.
* `FMT` expands tabs to 4 spaces, trims trailing blanks, collapses runs of blank
  lines to one, and word-wraps long lines at column `width` (0 disables wrapping).
