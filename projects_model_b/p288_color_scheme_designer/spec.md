# Color Scheme Designer — Model-B Specification

## Protocol
Pure stdin -> stdout. One command per line, tokens separated by whitespace.
Blank lines and lines beginning with `#` are ignored. `EXIT` or `QUIT` stops with status 0.
Malformed input always prints an `ERR <CODE>` line and processing continues.

## Palette model
A color has `id`, canonical `#RRGGBB` hex, `role`, luminance `lum` (0..10000), and `score`.
IDs are 1..12 characters from lowercase `a-z`, digits, and underscore.
Roles: `primary`, `accent`, `neutral`, `background`, `text`.
`lum = (2126*r + 7152*g + 722*b) // 255`.
`score = 10000 - abs(lum - 5000) + role_bonus`, with bonuses 200/150/100/50/0.

## Commands
- `DEFINE <id> <hex> <role>` — create; duplicate ID is `ERR DUP_ID`.
- `UPDATE <id> <hex> [role]` — replace color, preserving role unless supplied.
- `REMOVE <id>` — delete existing color.
- `ROLLBACK <n>` — undo up to `n` mutations; emits actual count.
- `FILTER <role|ALL> <min_lum> <max_lum>` — sorted rows, or `NONE`.
- `LEADERBOARD <k>` — descending score, ascending ID tie-break, or `NONE`.
- `REPORT` — count, role counts, average/median/P90/min/max luminance, average score.

## Canonical output
`OK DEFINED <id>`, `OK UPDATED <id>`, `OK REMOVED <id>`, `OK ROLLBACK <n>`.
Filter rows: `ROW id=<> hex=<> role=<> lum=<> score=<>`.
Ranks: `RANK rank=<n> id=<> score=<>`.
Report lines: `COUNT`, five `ROLE <name> <count>`, `AVG_LUM`, `MEDIAN_LUM`,
`P90_LUM`, `MIN_LUM`, `MAX_LUM`, `AVG_SCORE`.
P90 index is `((count * 9) // 10)`, clamped to the final element.

## Errors
`ERR ARITY`, `ERR UNKNOWN_CMD`, `ERR BAD_ID`, `ERR BAD_HEX`, `ERR BAD_ROLE`,
`ERR BAD_ARG`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR EMPTY`.
All arithmetic is integer floor arithmetic; no floating point or clocks are used.
