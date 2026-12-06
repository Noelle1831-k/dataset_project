# FunMatch — headless memory-matching engine (line protocol)

All input is read line by line from stdin; blank lines are ignored; `QUIT` or EOF exits 0.
Every command prints exactly one line (or a header line plus payload lines). Invalid input
never crashes: it prints `ERR <CODE>` and the session continues.

## Commands

### CREATE <game_id> <theme> <rows> <cols>
Builds a game of `rows*cols` cards (rows 1..8, cols 1..8, product even and <= 64).
The deck holds `pairs = rows*cols/2` symbols, each twice: pair `p` (0-based) gets
`palette[theme][p % len] + "-" + (p+1)`, then the deck is Fisher-Yates shuffled with a
Park-Miller LCG seeded from the game id, theme and card count. Card index `i` maps to
row `i / cols`, col `i % cols`.
Output: `OK CREATED <gid> <cards>`

Errors: `ERR ARG_COUNT`, `ERR THEME`, `ERR DIM`, `ERR EXISTS`, `ERR LIMIT` (200 games max).

### FLIP <game_id> <index>
Flips one hidden card face up. The first flip of a pair outputs
`OK REVEAL <gid> <index> <symbol>`. The second flip completes a move (`moves += 1`):
- same symbol -> both cards matched, `matches += 1`, `streak += 1`, score += `100 + 25*streak`,
  output `OK MATCH <gid> <index> <symbol> <score>`; if every pair is matched the game
  becomes `won` and a further line `OK WIN <gid> <score> <moves>` is printed.
- different symbol -> both cards flip back, `streak = 0`, `score = max(0, score - 10)`,
  output `OK MISS <gid> <index> <symbol> <score>`.

Errors: `ERR NO_GAME`, `ERR ARG_COUNT`, `ERR INDEX`, `ERR CARD_STATE`, `ERR STATUS` (game already won).

### UNDO <game_id>
Restores the snapshot taken before the most recent flip (bounded 32-deep stack).
Output: `OK UNDO <gid> <score>` — or `ERR NO_HISTORY`.

### STATS <game_id>
Output: `STATS <gid> <status> <moves> <matches> <pairs_left> <score> <accuracy_bp> <streak> <best_streak>`
`accuracy_bp = matches*10000 // moves` (0 when no moves), integer floor division on non-negative values.

### LIST [<theme>] [<status>]
`status` is `playing`, `won` or `all`. Filter games, then sort by score desc, matches desc,
game id asc. Output header `LIST <count>` then one `G <gid> <theme> <score> <matches> <status>` per game.

### RANK <theme> <k>
Top `k` (1..100) games of a theme, sorted by score desc, matches desc, moves asc, id asc.
Output header `RANK <count>` then `R <position> <gid> <score> <matches>` lines.

### REMOVE <game_id>
Deletes the game and its history. Output `OK REMOVED <gid>`; `ERR NO_GAME` if absent.

## Global validation
- Identifiers: 1..16 chars, ASCII alphanumerics plus `_`, `-`, `.`.
- Integers: optional sign, ASCII digits only, magnitude <= 1000000.
- Unknown command -> `ERR UNKNOWN`.
- All arithmetic is exact integer arithmetic; no floating point is used anywhere.
