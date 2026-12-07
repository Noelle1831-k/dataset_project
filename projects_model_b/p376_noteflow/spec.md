# NoteFlow Model-B CLI

NoteFlow is a deterministic line-oriented note workspace. Every command reads one
line from standard input and writes zero or more lines to standard output. Blank
lines are ignored. `EXIT`, `QUIT`, or end-of-file terminates with status 0.

## Note model

A note has an identifier, title, color, priority (1..5), word count (0..100000),
and optional directed flow links. Active notes receive a stable score:
`words + 200 * priority + 25 * outgoing + 10 * incoming`. Links only count while
both endpoints are active. Identifiers are case-sensitive and use letters,
digits, `_`, or `-`.

## Commands

- `CREATE <id> title=<text> color=<color> priority=<1..5> words=<0..100000>`
  creates an active note and prints `OK CREATE <id>`.
- `UPDATE <id> [title=...] [color=...] [priority=...] [words=...]` changes one
  or more supplied fields and prints `OK UPDATE <id>`.
- `REMOVE <id>` tombstones an active note and prints `OK REMOVE <id>`.
- `LINK <source> <target>` adds a directed flow edge and prints
  `OK LINK <source> <target>`.
- `ROLLBACK <n>` restores state from before the last `n` successful mutations
  and prints `OK ROLLBACK <n>`.
- `FILTER [color=...] [priority=...] [min_words=...] [max_words=...]
  [linked=0|1] [title=...] [sort=<field>] [dir=asc|desc] [limit=<n>]`
  prints one `RESULT ...` summary followed by matching `NOTE ...` rows.
- `INSPECT <id>` prints a detailed active-note row with rank and word percentile.

Colors are `amber`, `blue`, `green`, `rose`, `slate`, and `violet`. Sort fields
are `id`, `title`, `words`, `priority`, `score`, `out`, and `in`. Primary order
is selected by `sort` and `dir`; ties always resolve by identifier ascending.

## Output and errors

Ranking is score descending then identifier ascending. Integer averages, lower
medians, nearest-rank p90 values, and percentiles are used so every language
produces identical bytes. Invalid input prints `ERR <CODE>` and never crashes.
Recovery is immediate: the next valid command is processed normally.
