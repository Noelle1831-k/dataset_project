# SmartNews — personalized news recommendation engine (line protocol)

One command per line on stdin, one response line per command on stdout. Blank lines
are ignored, `QUIT` or EOF terminates with exit code 0. Every invalid input yields
`ERR <CODE> ...` on stdout and the process keeps running (exit code stays 0).

Identifiers: 1..15 chars of ASCII letters, digits, `_` or `-`.
Basis points: integers in `0..10000`. Default topic preference weight is 3000.

## Commands

1. `ADD <article_id> <topic> <quality_bp> <freshness_bp> <author_id>`
   -> `OK ADD <id>` | `ERR DUP <id>` | `ERR CAP articles` | `ERR ARG ADD` |
   `ERR RANGE quality|freshness` | `ERR ARGS ADD`
2. `DEL <article_id>` -> `OK DEL <id>` | `ERR NOENT <id>` (history-visible)
3. `PREF <user_id> <topic> <weight_bp>` -> `OK PREF <user> <topic> <weight>`
   (upsert) | `ERR RANGE weight` | `ERR CAP prefs`
4. `TOUCH <article_id>` -> `OK TOUCH <id> reads=<n> fresh=<f>`
   increments `reads`, raises freshness by 250 capped at 10000.
5. `TICK <delta_ms>` -> `OK TICK now=<now_ms> articles=<n>`
   freshness decays by `delta_ms / 100` bp per article, floored at 0.
6. `REC <user_id> <k>` -> `REC <id>:<score> ...` (k in 1..50) | `REC NONE`
   `score = (quality*5 + freshness*3 + pref*4) / 12` (integer floor, non-negative)
   Order: score desc, quality desc, freshness desc, article id asc.
7. `LIST <topic>` -> `LIST <id>:<quality>:<freshness> ...` (id asc) | `LIST EMPTY`
8. `STATS` -> `STATS articles=<n> topics=<n> authors=<n> prefs=<n> reads=<n>
   avg_quality=<n> avg_fresh=<n> top_topic=<t> top_author=<a>`
   Averages are integer floors; `top_*` is max article count with lexicographic
   tie-break, `-` when the catalog is empty.
9. `UNDO` -> `OK UNDO <op>` | `ERR EMPTY` — restores the state before the most
   recent accepted mutation (all mutations are undoable, stack depth 16).
10. `QUIT` -> terminate silently.

Unknown command: `ERR CMD <token>`. Malformed token: `ERR ARG <cmd>`;
wrong argument count: `ERR ARGS <cmd>`.
