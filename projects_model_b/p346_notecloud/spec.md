# NoteCloud — Model-B protocol specification

Line protocol on stdin/stdout. Blank lines are ignored, `EXIT`/`QUIT` stops with code 0,
EOF also stops with code 0. Every malformed or rejected request prints `ERR <CODE>`.

All numeric state is integer. Words are 0..100000, revisions and identifiers are
monotonic positive integers. Output is deterministic; sorting always ends with a
unique tie-break on note id.

## Commands

| Command | Parameters | Success output |
|---|---|---|
| `REGISTER` | `name=` (lowercase 1..40), `visibility=private\|shared` | `OK NB <id> <name> <visibility>` |
| `ADD` | `nb=`, `title=`, `words=`, optional `tags=`, `pinned=0\|1` | `OK NOTE <id> nb=<nb> title=<t> tags=<tags> words=<w> pinned=<p> rev=1` |
| `UPDATE` | `note=`, at least one of `title`,`tags`,`words`,`pinned` | `OK UPD <id> rev=<r> title=<t> tags=<tags> words=<w> pinned=<p>` |
| `REMOVE` | `note=` | `OK RM <id> nb=<nb>` |
| `ROLLBACK` | `steps=` (1..journal length) | `OK RB <k> rev=<global rev>` |
| `FILTER` | `nb=`, optional `tag=`, `minw=`, `maxw=`, `pinned=`, `sort=words\|title\|id`, `top=` | `OK FILTER <count>` + `N <id> <title> <tags> <words> <pinned>` rows |
| `REPORT` | optional `nb=` | `OK REPORT nb=<nb\|ALL> notes=<n> words=<total> mean=<floor mean> median=<lower median> pinned=<p> top_tag=<tag\|-> ntags=<u> rev=<rev>` |

Tags are canonicalised to lowercase, deduplicated and sorted; `-` means "no tags".
Default FILTER sort is `words` descending, then title ascending, then id ascending.

## Error codes

`ERR SYNTAX`, `ERR ARGS`, `ERR UNKNOWN_CMD`, `ERR VALUE`, `ERR NO_NB`,
`ERR DUP_NAME`, `ERR NO_NOTE`, `ERR RANGE`.
