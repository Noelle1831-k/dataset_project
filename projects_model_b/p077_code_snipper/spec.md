# CodeSnipper Model-B Specification

## Protocol
One command per stdin line. Blank lines are ignored. `EXIT`, `QUIT`, and EOF end the
engine with status 0. Commands and keys are case-sensitive; malformed input prints
`ERR <CODE>` and processing continues. Every command exits 0.

## Domain
A snippet has an integer id, language, title, comma-separated tags, line count, and
quality in 0..100. Tags are normalized to sorted order; `-` means no tags. Supported
languages are c, cpp, cs, go, java, js, php, py, rb, rs, ts.

## Commands
- `REGISTER id=INT lang=TOKEN title=TOKEN tags=TAGLIST lines=INT quality=INT`
- `UPDATE id=INT [lang=TOKEN] [title=TOKEN] [tags=TAGLIST] [lines=INT] [quality=INT]`
- `REMOVE id=INT`
- `ROLLBACK steps=INT` (undo the last N mutations; 0 is a valid no-op)
- `FILTER [lang=TOKEN] [tag=TAG] [min_quality=INT] [max_lines=INT] [sort=quality|lines|id|title] [order=asc|desc] [limit=INT]`
- `LEADERBOARD [lang=TOKEN|*] [limit=INT]` (quality desc, lines desc, id asc)
- `REPORT [id=INT] [lang=TOKEN]` (one snippet when id is present, otherwise integer stats)

## Output
`SNIP id=... lang=... quality=... lines=... title=... tags=...`
`FILTER total=... shown=...` then `SNIP` rows.
`LEADERBOARD total=... shown=...` then `RANK pos=... id=... quality=... lines=... title=...`.
`REPORT total=... langs=... tags=... avg_q=... median_q=... p90_q=... low=... high=...`.
All statistics use exact integer floor division; median rounds halves down.

## Errors
SYNTAX, BAD_ARG, BAD_LANG, BAD_TAGS, DUP_ID, NOT_FOUND, BAD_CMD, EMPTY, CAPACITY.
