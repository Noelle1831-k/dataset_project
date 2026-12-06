# Music Scale Explorer — CLI contract

Pure `stdin` -> `stdout`. Whitespace-separated tokens, one command per line.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Unknown/invalid commands print exactly one `ERR <CODE>` line and continue.

## State
A registry of at most 64 scales. Each scale: `id`, `name`, `root` (0..11),
`degrees` (3..8 strictly increasing pitch offsets, first always 0),
`plays` (non-negative counter), `rev`.

History stack keeps at most 256 inverse records for `UNDO`.

## Error codes
`ERR SYNTAX` | `ERR ARG` | `ERR RANGE` | `ERR DUP` | `ERR NOTFOUND` | `ERR LIMIT` | `ERR UNKNOWN_CMD`

## Commands
1. `ADD <id> <name> <root> <d1,d2,...>`
   - id: 1..8 chars of `[A-Za-z0-9_]`, first char must be alphanumeric.
   - name: 1..12 chars of `[A-Za-z0-9_]`.
   - root: integer in 0..11.
   - degrees: comma separated, 3..8 values, each 0..11, first must be 0,
     strictly increasing. Duplicate id -> `ERR DUP`; registry full -> `ERR LIMIT`.
   - Success: `OK ADD <id>`.
2. `DEL <id>` — `OK DEL <id>`; missing -> `ERR NOTFOUND`.
3. `TRANSPOSE <id> <delta>` — delta in -11..11, `root = ((root + delta) % 12 + 12) % 12`.
   - Success: `OK TRANSPOSE <id> <root>`.
4. `PLAY <id> <n>` — n in 1..32. Notes are `(root + degrees[i % len]) % 12` for
   `i = 0..n-1`; `plays` increments by one per PLAY command.
   - Success: `PLAY <id> <pc0> <pc1> ... <pc(n-1)>`.
5. `LIST <lo> <hi>` — lo,hi in 3..8 and lo <= hi. Emits one `SCALE <id> <name> <root>
   <degcount> <span> <plays>` per matching scale sorted by (degcount asc, name asc,
   id asc), then `END <count>`. `span` is the largest degree offset.
6. `TOP <k>` — k in 1..10. Ranking by `plays` descending, then `id` ascending.
   Emits `TOP <rank> <id> <plays>` (rank starting at 1) then `END <count>`.
7. `STATS` — `STATS count=<c> plays=<p> avgdeg=<a> avgspan=<s> maxspan=<x>
   minspan=<y> sumnotes=<z>`; averages are floor division of non-negative sums
   (zero when the registry is empty).
8. `UNDO <n>` — n in 1..64. Reverts at most n recorded mutations (most recent
   first) and prints `UNDO <applied> <remaining>`.

Every numeric value is an exact integer; no floating point is used anywhere.
