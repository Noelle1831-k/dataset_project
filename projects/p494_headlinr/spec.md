# Headlinr — Line Protocol Spec

All integers, exact arithmetic, deterministic. Input on stdin, one command per line.
Blank lines ignored. `EOF` or `QUIT` terminates with exit 0. Unknown/invalid input
prints `ERR <CODE>` on stdout and returns to the next line (exit code stays 0).

## State

- Article: id (string, `[A-Za-z0-9_]+`), topic (token), source (token), base score
  (integer 0..100), words (integer 1..1000), bookmarked flag.
- Preferences: topic weights and source weights, each an integer 1..9, default 5.
- Preference changes are undoable. Article mutations are undoable.

## Commands

| Command | Form | Output |
|---|---|---|
| `ADD` | `ADD <id> <topic> <source> <score> <words> [B]` | `OK ADDED <id>` / `ERR DUP` |
| `PREF` | `PREF T <topic> <w>` or `PREF S <source> <w>` | `OK PREF <key> <w>` |
| `DROP` | `DROP T <topic>` or `DROP S <source>` | `OK DROP <key>` / `ERR NOENT` |
| `UPDATE` | `UPDATE <id> <score> <words>` | `OK UPDATE <id> <rel>` |
| `DEL` | `DEL <id>` | `OK DEL <id>` / `ERR NOENT` |
| `UNDO` | `UNDO [n]` | `OK UNDO <applied>` / `ERR EMPTY` |
| `TOP` | `TOP <k>` | `OK TOP <k>` then `<rank> <id> <rel>` lines, then `END` |
| `LIST` | `LIST [topic] [source]` | `OK LIST <count>` , `<id> <rel>`, `END` |
| `GET` | `GET <id>` | `OK GET <id>` + detail lines + `END` / `ERR NOENT` |
| `BOOK` | `BOOK <id> <0|1>` | `OK BOOK <id> <flag>` / `ERR NOENT` |
| `STATS` | `STATS` | `OK STATS` + 6 `k=v` lines + `END` |

## Relevance formula (integer)

```
rel = (base * tw * 2 + words_bonus + bm_bonus) // 10
tw = topic weight (default 5), sw = source weight (default 5)
words_bonus = min(words, 400) * 3
bm_bonus   = 250 if bookmarked else 0
score_factor = (base * tw * 2 + words_bonus + bm_bonus)
rel = score_factor // 10
```

Additionally source weight contributes: `tw_eff = (tw * 3 + sw) // 4` used in place of tw
when the source has an explicit preference. All intermediates non-negative; floor
division is on non-negative values only.

Final: `rel = (base * tw_eff * 2 + min(words,400) * 3 + (bookmarked ? 250 : 0)) // 10`

## Ranking (TOP)

Sort by `rel` descending, then `words` descending, then id lexicographic ascending.
`TOP <k>`: k must be integer 1..100; if k > count, emit all.

## LIST

Optional filters: topic only, source only, or both. Order: id lexicographic ascending.

## STATS output lines

```
total=<count>
bookmarked=<count>
topics=<distinct topic count>
sources=<distinct source count>
mean_rel=<integer floor mean, 0 if empty>
max_rel=<integer max, 0 if empty>
```

## UNDO

History stack of 1000 max entries. `UNDO` (no arg) = 1 step; `UNDO n` = n steps
capped at available. Returns count actually applied. `ERR EMPTY` if nothing to undo.
`ERR ARG` for bad n.

## Error codes

`ERR ARG`, `ERR DUP`, `ERR NOENT`, `ERR EMPTY`, `ERR RANGE`, `ERR CMD`.
